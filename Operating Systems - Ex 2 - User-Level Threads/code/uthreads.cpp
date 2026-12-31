#include "uthreads.h"
#include <iostream>
#include <list>
#include <stdio.h>
#include <setjmp.h>
#include <signal.h>
#include <sys/time.h>
#include <set>
#include <thread>
#include <unordered_map>
#include <unordered_set>

#define RETURN_LIBRARY_ERROR (-1)
#define RETURN_SYSTEM_CALL_ERROR (1)
#define RETURN_PROGRAM_END (0)


#ifdef __x86_64__
/* code for 64 bit Intel arch */
typedef unsigned long address_t;
#define JB_SP 6
#define JB_PC 7

/* A translation is required when using an address of a variable.
   Use this as a black box in your code. */
address_t translate_address(address_t addr) {
    address_t ret;
    asm volatile("xor    %%fs:0x30,%0\n"
        "rol    $0x11,%0\n"
        : "=g" (ret)
        : "0" (addr));
    return ret;
}

#else
/* code for 32 bit Intel arch */

typedef unsigned int address_t;
#define JB_SP 4
#define JB_PC 5


/* A translation is required when using an address of a variable.
   Use this as a black box in your code. */
address_t translate_address(address_t addr)
{
    address_t ret;
    asm volatile("xor    %%gs:0x18,%0\n"
                 "rol    $0x9,%0\n"
    : "=g" (ret)
    : "0" (addr));
    return ret;
}
#endif


typedef void (*timer_handler_t)(int);


class Thread;
class Scheduler;
class Timer;
class Thread_table;

/* ========================= THREAD =========================*/

void mask_timer() {
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGVTALRM);
    // mask only SIGVTALRM preserving cur mask
    sigprocmask(SIG_BLOCK, &set, nullptr);
}

void unmask_timer() {
    sigset_t current_set;
    sigprocmask(SIG_SETMASK, nullptr, &current_set); // Get the current signal mask

    sigset_t new_set = current_set;
    sigdelset(&new_set, SIGVTALRM); // Remove SIGVTALRM from the mask

    // unmask only SIGVTALRM
    sigprocmask(SIG_SETMASK, &new_set, nullptr);
}


class Thread {
private:
    char *stack = nullptr;
    sigjmp_buf env{};

public:
    int quantums = 0;
    int id;

    Thread(unsigned int id, thread_entry_point entry_point) {
        this->id = id;
        this->stack = new char[STACK_SIZE];

        /*stack grows upwards*/
        address_t sp = (address_t) this->stack + STACK_SIZE - sizeof(address_t);
        address_t pc = (address_t) entry_point;
        sigsetjmp(this->env, 1);
        (this->env->__jmpbuf)[JB_SP] = translate_address(sp);
        (this->env->__jmpbuf)[JB_PC] = translate_address(pc);
        sigemptyset(&this->env->__saved_mask);
    }

    ~Thread() {
        delete[] this->stack;
        this->stack = nullptr;
    }

    void jump() {
        siglongjmp(this->env, 1);
    }

    void save_state() {
        sigsetjmp(this->env, 1);
    }
};

/* ========================= TIMER =========================*/
class Timer {
public:
    int quantum_usecs;

    explicit Timer(int quantum_usecs) {
        this->quantum_usecs = quantum_usecs;
    }

    bool one_time_timer() const {
        struct itimerval timer_info = {};
        timer_info.it_value.tv_sec = quantum_usecs / 1000000;
        timer_info.it_value.tv_usec = quantum_usecs % 1000000;
        timer_info.it_interval.tv_sec = 0;
        timer_info.it_interval.tv_usec = 0;

        /*is a system call*/
        if (setitimer(ITIMER_VIRTUAL, &timer_info, nullptr)) {
            return false; /*error*/
        }

        unmask_timer();

        return true;
    }
};


/* ========================= THREAD TABLE =========================*/
class Thread_table {
private:
    std::unordered_set<Thread *> *threads = nullptr;
    std::unordered_set<Thread *> *blocked_threads = nullptr;
    std::unordered_map<Thread *, int> *sleeping_threads = nullptr;
    std::list<Thread *> *ready_queue = nullptr;
    Thread *running_thread = nullptr;

public:
    Thread_table() {
        try {
            this->threads = new std::unordered_set<Thread *>();
            this->blocked_threads = new std::unordered_set<Thread *>();
            this->sleeping_threads = new std::unordered_map<Thread *, int>();
            this->ready_queue = new std::list<Thread *>();
        } catch (std::bad_alloc &e) {
            std::cerr << "system error: Thread table allocation error: " << e.what() << std::endl;
            if (this->threads) delete this->threads;
            if (this->blocked_threads) delete this->blocked_threads;
            if (this->sleeping_threads) delete this->sleeping_threads;
            if (this->ready_queue) delete this->ready_queue;

            this->threads = nullptr;
            this->blocked_threads = nullptr;
            this->sleeping_threads = nullptr;
            this->ready_queue = nullptr;
            exit(RETURN_SYSTEM_CALL_ERROR);
        }
    }

    ~Thread_table() {
        if (this->threads != nullptr) {
            for (Thread *t: *threads) {
                delete t;
            }
        }

        delete this->threads;
        delete this->blocked_threads;
        delete this->sleeping_threads;
        delete this->ready_queue;

        this->threads = nullptr;
        this->blocked_threads = nullptr;
        this->sleeping_threads = nullptr;
        this->ready_queue = nullptr;
    }


    /*threads*/
    int thread_count() const {
        return this->threads->size();
    }

    bool is_thread_running(Thread *thread) const {
        if (this->running_thread == thread) {
            return true;
        }
        return false;
    }

    Thread *get_running_thread() const {
        return this->running_thread;
    }

    void set_running_thread(Thread *thread) {
        this->running_thread = thread;
    }

    Thread *get_thread_pointer(int tid) const {
        for (auto it = this->threads->begin(); it != this->threads->end(); ++it) {
            if ((*it)->id == tid) {
                return *it;
            }
        }
        return nullptr;
    }

    int get_smallest_unused_tid() const {
        std::set<int> used_tids; // A set to store the used tids

        for (auto thread: *this->threads) {
            used_tids.insert(thread->id);
        }

        int smallest_unused_tid = 0;
        for (int tid: used_tids) {
            if (tid > smallest_unused_tid) {
                return smallest_unused_tid;
            }
            smallest_unused_tid = tid + 1;
        }
        return smallest_unused_tid;
    }

    void add_to_threads(Thread *thread) const {
        this->threads->insert(thread); // Insert the thread pointer into the unordered set
    }

    void remove_from_threads(Thread *thread) const {
        this->threads->erase(thread); // Removes the thread pointer from the unordered set
    }

    /*ready*/
    bool is_thread_in_ready(Thread *thread) const {
        for (auto it = this->ready_queue->begin(); it != this->ready_queue->end(); ++it) {
            if (*it == thread) {
                return true;
            }
        }
        return false;
    }

    Thread *next_ready() const {
        if (this->ready_queue->empty()) {
            return nullptr;
        }
        return this->ready_queue->front();
    }

    void ready_queue_cyclic_shift() const {
        Thread *thread = this->next_ready();
        this->ready_queue->pop_front();
        this->ready_queue->push_back(thread);
    }

    void remove_from_ready_queue(Thread *thread) const {
        this->ready_queue->remove(thread);
    }

    void add_to_ready_queue(Thread *thread) const {
        this->ready_queue->push_back(thread);
    }

    /*sleeping*/
    void add_to_sleeping_threads(Thread *thread, int quantum_num) const {
        // Check if the thread already exists in the sleeping_threads map
        auto found_pair = this->sleeping_threads->find(thread);

        if (found_pair == this->sleeping_threads->end()) {
            // If the thread is not found, insert it with the specified quantum number
            (*this->sleeping_threads)[thread] = quantum_num;
        } else {
            // If the thread already exists, increment its current quantum value
            (*this->sleeping_threads)[thread] = found_pair->second + quantum_num;
        }
    }

    void remove_from_sleeping_threads(Thread *thread) const {
        this->sleeping_threads->erase(thread);
    }

    void update_sleeping_threads() {
        for (auto it = this->sleeping_threads->begin(); it != this->sleeping_threads->end();) {
            it->second--;

            if (it->second == 0) {
                if (!is_thread_blocked(it->first)) {
                    add_to_ready_queue(it->first);
                }
                it = this->sleeping_threads->erase(it);
            } else {
                ++it;
            }
        }
    }

    bool is_thread_sleeping(Thread *thread) const {
        auto it = sleeping_threads->find(thread);
        if (it != sleeping_threads->end()) {
            return true;
        }
        return false;
    }

    /*blocked*/
    void add_to_blocked(Thread *thread) const {
        blocked_threads->insert(thread);
    }

    void remove_from_blocked(Thread *thread) const {
        blocked_threads->erase(thread);
    }

    void resume(Thread *thread) const {
        blocked_threads->erase(thread);
        if (!is_thread_sleeping(thread)) {
            add_to_ready_queue(thread);
        }
    }

    bool is_thread_blocked(Thread *thread) const {
        return blocked_threads->find(thread) != blocked_threads->end();
    }

};


/* ========================= SCHEDULER =========================*/
Thread *thread0;

class Scheduler {
    /*_______________ singleton _______________ */
private:
    static Scheduler *scheduler;

public:
    static bool setup(int quantum_usecs) {
        try {
            thread0 = new Thread(0, nullptr);
            scheduler = new Scheduler(quantum_usecs);
        } catch (std::bad_alloc &e) {
            free_scheduler();
            std::cerr << "system error: couldn't allocate the scheduler singleton" << std::endl;
            exit(RETURN_SYSTEM_CALL_ERROR);
        }

        scheduler->thread_table->add_to_threads(thread0);
        scheduler->thread_table->set_running_thread(thread0);
        thread0->quantums++;
        scheduler->tot_quantums++;
        bool success = scheduler->timer->one_time_timer();
        if (!success) {
            free_scheduler();
            std::cerr << "system error: couldn't set the scheduler timer" << std::endl;
            exit(1);
        }
        return true;
    }

    static Scheduler *get_scheduler() {
        return scheduler;
    }

    static void free_scheduler() {
        if (scheduler) delete scheduler;
        scheduler = nullptr;
    }

    static void timer_handler(int sig) {
        scheduler->load_next_thread();
    }

    /*_______________ object _______________ */
    Timer *timer = nullptr;
    Thread_table *thread_table = nullptr;
    int tot_quantums = 0;


    void load_next_thread() {
        this->tot_quantums++;
        Thread *leaving_thread = thread_table->get_running_thread();
        Thread *coming_thread = thread_table->next_ready();


        if (!coming_thread) {
            coming_thread = leaving_thread;
        }


        if (leaving_thread != nullptr) {
            /*terminated thread*/
            leaving_thread->save_state();
            thread_table->add_to_ready_queue(leaving_thread);
        }

        thread_table->remove_from_ready_queue(coming_thread);
        this->thread_table->set_running_thread(coming_thread);

        timer->one_time_timer();
        coming_thread->quantums++;
        thread_table->update_sleeping_threads();
        coming_thread->jump();
    }

    int add_new_thread(thread_entry_point entry_point) const {
        int smallest_unused_tid = thread_table->get_smallest_unused_tid();

        Thread *new_thread = new Thread(smallest_unused_tid, entry_point);

        this->thread_table->add_to_ready_queue(new_thread);
        this->thread_table->add_to_threads(new_thread);


        return smallest_unused_tid;
    }

    //remove thread
    void terminate_thread(Thread *thread) {
        this->thread_table->remove_from_ready_queue(thread);
        this->thread_table->remove_from_sleeping_threads(thread);
        this->thread_table->remove_from_blocked(thread);
        this->thread_table->remove_from_threads(thread);
        delete thread;
    }

    void block_thread(Thread *thread) {
        this->thread_table->remove_from_ready_queue(thread);
        this->thread_table->add_to_blocked(thread);
        if (thread == this->thread_table->get_running_thread()) {
            Thread *running_thread = this->thread_table->get_running_thread();
            this->thread_table->set_running_thread(running_thread);
            running_thread->save_state(); /*very important when setting null*/
            this->load_next_thread();
        }
    }

    void resume_thread(Thread *thread) const {
        this->thread_table->resume(thread);
    }

    void sleep_thread(int quantum_num) {
        Thread *running_thread = this->thread_table->get_running_thread();
        this->thread_table->add_to_sleeping_threads(running_thread, quantum_num);
        this->thread_table->set_running_thread(nullptr);
        running_thread->save_state(); /*very important when setting null*/
        load_next_thread();
    }

private:
    ~Scheduler() {
        delete timer;
        delete thread_table;
        thread_table = nullptr;
        this->timer = nullptr;
    }

    explicit Scheduler(int quantum_usecs) {
        try {
            this->timer = new Timer(quantum_usecs);
            this->thread_table = new Thread_table();
        } catch (std::bad_alloc &e) {
            free_scheduler();
            std::cerr << "system error: Scheduler alloc failed" << std::endl;
            exit(1);
        }


        //set_timer_handler
        struct sigaction sa = {0};
        sa.sa_handler = timer_handler;
        if (sigaction(SIGVTALRM, &sa, nullptr) < 0) {
            free_scheduler();
            std::cerr << "system error: sigaction failed in Scheduler" << std::endl;
            exit(1);
        }
    }
};

/*in c++11 static members get inited outside and declared inside*/
Scheduler *Scheduler::scheduler = nullptr;




/* ========================= GLOABAL SCOPE =========================*/


/* ============== cleanup when the running thread isn't main ==============*/
sigjmp_buf cleanup_buf;
bool cleanup_flag = false;
bool cleanup_terminated_flag = false;
int return_value = false;

void clean_up_terminated() {
    Thread *running = Scheduler::get_scheduler()->thread_table->get_running_thread();
    Scheduler::get_scheduler()->thread_table->set_running_thread(nullptr);
    Scheduler::get_scheduler()->terminate_thread(running);
    Scheduler::get_scheduler()->load_next_thread();
}

Thread *termination_thread = new Thread(-1, clean_up_terminated);


void setup_cleanup_trap() {
    sigsetjmp(cleanup_buf, 0);

    if (cleanup_flag) {
        Scheduler::free_scheduler();
        delete termination_thread;
        exit(return_value);
    }
}

void cleanup_exit(int return_val) {
    cleanup_flag = true;
    return_value = return_val;
    siglongjmp(cleanup_buf, return_val);
}



/* ============== lib ==============*/
int uthread_init(int quantum_usecs) {
    setup_cleanup_trap();

    if (quantum_usecs <= 0) {
        /*dont need to free obv*/
        std::cerr << "thread library error: init failed" << std::endl;
        return RETURN_LIBRARY_ERROR;
    }
    Scheduler::setup(quantum_usecs);
    return 0;
}

int uthread_spawn(thread_entry_point entry_point) {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();
    if (!entry_point || s->thread_table->thread_count() >= MAX_THREAD_NUM) {
        std::cerr << "thread library error: spawn failed, either null entry point or reached max threads" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }
    try {
        int id = s->add_new_thread(entry_point);
        unmask_timer();
        return id;
    } catch (std::bad_alloc &e) {
        std::cerr << "system error: alloc for spawn new thread failed" << std::endl;
        cleanup_exit(RETURN_SYSTEM_CALL_ERROR);
        return RETURN_SYSTEM_CALL_ERROR; /*unreachable because of clean up trap*/
    }
}


int uthread_terminate(int tid) {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();

    if (tid == 0) {
        cleanup_exit(RETURN_PROGRAM_END);
    }

    Thread *t_pointer = s->thread_table->get_thread_pointer(tid);
    if (!t_pointer) {
        std::cerr << "thread library error: terminate failed, thread not found" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }

    if (Scheduler::get_scheduler()->thread_table->get_running_thread() == t_pointer) {
        termination_thread->jump();
    }

    s->terminate_thread(t_pointer);
    unmask_timer();
    return 0;
}

int uthread_block(int tid) {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();

    if (tid == 0) {
        std::cerr << "thread library error: block failed, cant block tid 0" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }

    Thread *t_pointer = s->thread_table->get_thread_pointer(tid);
    if (!t_pointer) {
        std::cerr << "thread library error: block failed thread not found" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }

    s->block_thread(t_pointer);
    unmask_timer();
    return 0;
}

int uthread_resume(int tid) {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();
    Thread *t_pointer = s->thread_table->get_thread_pointer(tid);
    if (!t_pointer) {
        std::cerr << "thread library error: resume failed thread not found" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }

    bool is_blocked = s->thread_table->is_thread_blocked(t_pointer);
    if (!is_blocked) {
        return 0;
    }
    s->resume_thread(t_pointer);
    unmask_timer();
    return 0;
}


int uthread_sleep(int num_quantums) {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();
    Thread *running_thread = s->thread_table->get_running_thread();

    if (running_thread == thread0 || num_quantums <= 0) {
        std::cerr << "thread library error: sleep failed, either tid=0 or quantums<0" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }
    s->sleep_thread(num_quantums + 1);
    unmask_timer();
    return 0;
}


int uthread_get_tid() {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();
    int running_thread = s->thread_table->get_running_thread()->id;
    unmask_timer();
    return running_thread;
}


int uthread_get_total_quantums() {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();
    int tot_quants = s->tot_quantums;
    unmask_timer();
    return tot_quants;
}

int uthread_get_quantums(int tid) {
    mask_timer();
    Scheduler *s = Scheduler::get_scheduler();
    Thread *t_pointer = s->thread_table->get_thread_pointer(tid);
    if (!t_pointer) {
        std::cerr << "thread library error: get_quantums failed, thread not found" << std::endl;
        unmask_timer();
        return RETURN_LIBRARY_ERROR;
    }
    unmask_timer();
    return t_pointer->quantums;
}
