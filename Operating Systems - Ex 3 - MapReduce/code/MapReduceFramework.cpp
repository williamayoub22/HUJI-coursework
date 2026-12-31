#include "MapReduceFramework.h"

#include <algorithm>
#include <iostream>
#include <thread>
#include <unordered_map>
#include <bits/ostream.tcc>
#include <atomic>

/* ___________________ BARRIER ___________________*/
#ifndef BARRIER_H
#define BARRIER_H
#include <mutex>
#include <condition_variable>
#include <vector>


class Barrier {
private:
    std::mutex mutex;
    std::condition_variable cv;
    int count;
    int generation;
    const int numThreads;

public:
    explicit Barrier(int numThreads)
        : count(0), generation(0), numThreads(numThreads) {
    }

    ~Barrier() = default;

    void barrier() {
        std::unique_lock<std::mutex> lock(mutex);
        int gen = generation;

        if (++count < numThreads) {
            cv.wait(lock, [this, gen] { return gen != generation; });
        } else {
            count = 0;
            generation++;
            cv.notify_all();
        }
    }
};
#endif // BARRIER_H


class Job;
class Thread;

typedef void (*worker_t)(Job *, Thread *);




/* ___________________ JOB ___________________*/
class Thread {
public:
    int id;
    std::thread std_thread;
    IntermediateVec intermediate_vec;

    Thread(int id, worker_t worker, Job *job) {
        this->id = id;
        this->intermediate_vec = IntermediateVec();
        this->std_thread = std::thread(worker, job, this);
    }
};


class Job {
public:
    const MapReduceClient &client;
    const InputVec &inputVec;
    IntermediateVec post_map_pairs_vec;
    OutputVec &outputVec;

    std::vector<Thread *> threads;

    std::vector<IntermediateVec> shuffleQueue;

    int multiThreadLevel;
    std::atomic<int> map_completed_count;
    std::atomic<int> shuffledVectorsCount;
    std::atomic<int> reduce_completed_count;
    std::atomic<int> total_intermediate_pairs;

    std::atomic<int> map_progress;
    std::atomic<int> shuffle_progress;
    std::atomic<int> reduce_progress;

    Barrier mapBarrier;
    Barrier shuffleBarrier;

    std::mutex shuffleQueueMutex;
    std::mutex outputVecMutex;
    std::mutex stateMutex;

    std::atomic<stage_t> stage;
    std::atomic<int> progress;

    Job(const MapReduceClient &client,
             const InputVec &inputVec,
             OutputVec &outputVec,
             int multiThreadLevel)
        : client(client),
          inputVec(inputVec),
          post_map_pairs_vec(),
          outputVec(outputVec),
          threads(),
          shuffleQueue(),
          multiThreadLevel(multiThreadLevel),
          map_completed_count(0),
          shuffledVectorsCount(0),
          reduce_completed_count(0),
          total_intermediate_pairs(0),
          map_progress(0),
          shuffle_progress(0),
          reduce_progress(0),
          mapBarrier(multiThreadLevel),
          shuffleBarrier(multiThreadLevel),
          shuffleQueueMutex(),
          outputVecMutex(),
          stateMutex(),
          stage(UNDEFINED_STAGE),
          progress(0) {}



    void updateStage(stage_t newStage) {
        if (newStage != stage) {
            stage = newStage;
        }
        progress = 0;
    }


    JobState getState() {
        std::lock_guard<std::mutex> lock(stateMutex);
        JobState state;
        state.stage = stage;

        switch (stage) {
            case MAP_STAGE:
                state.percentage = (float(map_progress.load()) / inputVec.size()) * 100;
                break;
            case SHUFFLE_STAGE:
                state.percentage = (float(shuffle_progress.load()) / total_intermediate_pairs.load()) * 100;
                break;
            case REDUCE_STAGE:
                if (!shuffleQueue.empty()) {
                state.percentage = (float(reduce_progress.load()) / shuffleQueue.size()) * 100;
                }else {
                    state.percentage = 100;
                }
                break;
            default:
                state.percentage = 0.0f;
                break;
        }

        return state;
    }

    void create_threads() {
        for (int i = 0; i < multiThreadLevel; ++i) {
            Thread *thread = new Thread(i, single_thread_map_reduce, this);
            threads.emplace_back(thread);
        }
    }


    static void single_thread_map_and_sort(Job *job, Thread *thread) { {
            std::lock_guard<std::mutex> lock(job->stateMutex);
            if (job->stage == UNDEFINED_STAGE) {
                job->updateStage(MAP_STAGE);
            }
        }

        while (true) {
            size_t old_val = job->map_completed_count.fetch_add(1);
            if (old_val >= job->inputVec.size()) {
                break;
            }


            job->map_progress.fetch_add(1);
            InputPair cur_input = job->inputVec[old_val];
            job->client.map(cur_input.first, cur_input.second, (JobHandle) thread);
        }

        std::sort(thread->intermediate_vec.begin(), thread->intermediate_vec.end(),
                  [](const IntermediatePair &a, const IntermediatePair &b) {
                      return *(a.first) < *(b.first);
                  });
    }


    static void shuffle(Job *job) { {
            std::lock_guard<std::mutex> lock(job->stateMutex);
            job->updateStage(SHUFFLE_STAGE);
        }


        while (true) {
            bool allEmpty = true;
            IntermediatePair maxPair;
            bool foundMax = false;

            std::unique_lock<std::mutex> lock(job->shuffleQueueMutex);

            for (auto &vec: job->threads) {
                if (!vec->intermediate_vec.empty()) {
                    allEmpty = false;
                    IntermediatePair &candidate = vec->intermediate_vec.back();
                    if (!foundMax || *(maxPair.first) < *(candidate.first)) {
                        maxPair = candidate;
                        foundMax = true;
                    }
                }
            }

            if (allEmpty) {
                break;
            }

            IntermediateVec newVector;
            for (auto &thread: job->threads) {
                while (!thread->intermediate_vec.empty() &&
                       !(*(thread->intermediate_vec.back().first) < *(maxPair.first)) &&
                       !(*(maxPair.first) < *(thread->intermediate_vec.back().first))) {
                    newVector.push_back(thread->intermediate_vec.back());
                    thread->intermediate_vec.pop_back();
                    job->shuffle_progress.fetch_add(1);
                }
            }

            job->shuffleQueue.push_back(newVector);
        }


    }

    static void single_thread_reduce(Job *job, Thread *thread) {

        {
            std::lock_guard<std::mutex> lock(job->stateMutex);
            if (job->stage == SHUFFLE_STAGE) {
                job->updateStage(REDUCE_STAGE);
            }
        }

        while (true) {
            size_t old_val = job->reduce_completed_count.fetch_add(1);
            if (old_val >= job->shuffleQueue.size()) {
                break;
            }

            job->reduce_progress.fetch_add(1);
            IntermediateVec *cur_input = &job->shuffleQueue[old_val];
            job->client.reduce(cur_input, (JobHandle) job);
        }
    }

    static void single_thread_map_reduce(Job *job, Thread *thread) {
        /*map and sort*/
        single_thread_map_and_sort(job, thread);

        job->mapBarrier.barrier();

        if (thread->id == 0) {
            /*store count of total pairs to calc the progress*/
            for (const auto &thread: job->threads) {
                job->total_intermediate_pairs += thread->intermediate_vec.size();
            }

            shuffle(job);
        }

        job->shuffleBarrier.barrier();

        single_thread_reduce(job, thread);
    }
};

void emit2(K2 *key, V2 *value, void *context) {
    try {
        Thread *thread = (Thread *) context;
        IntermediatePair post_map_output = IntermediatePair(key, value);
        thread->intermediate_vec.emplace_back(post_map_output);
    } catch (std::bad_alloc &e) {
        std::cout << "system error: allocation failed in emit2\n" << std::endl;
        exit(1);
    }
}

void emit3(K3 *key, V3 *value, void *context) {
    try {
        Job *job = (Job *) context;
        std::lock_guard<std::mutex> lock(job->outputVecMutex);
        OutputPair post_reduce_output = OutputPair(key, value);
        job->outputVec.emplace_back(post_reduce_output);
    } catch (std::bad_alloc &e) {
        std::cout << "system error: allocation failed in emit2\n" << std::endl;
        exit(1);
    }catch (std::system_error &e) {
        std::cout << "system error: mutex lock failed in emit3\n" << std::endl;
        exit(1);
    }
}


JobHandle startMapReduceJob(const MapReduceClient &client,
                            const InputVec &inputVec,
                            OutputVec &outputVec,
                            int multiThreadLevel) {
    /*body*/

    try {
        Job *new_job = new Job(client, inputVec, outputVec, multiThreadLevel);
        new_job->create_threads();
        return (JobHandle) new_job;
    } catch (std::bad_alloc &e) {
        std::cout << "system error: allocation failed in startMapReduceJob\n" << std::endl;
        exit(1);
    }catch (std::system_error &e) {
        std::cout << "system error: mutex or thread fail in startMapReduceJob\n" << std::endl;
        exit(1);
    }
}


void getJobState(JobHandle job, JobState *state) {
    try {
        Job *job_pointer = (Job *) job;
        *state = job_pointer->getState();
    } catch (std::bad_alloc &e) {
        std::cout << "system error: allocation failed in getJobState\n" << std::endl;
        exit(1);
    }catch (std::system_error &e) {
        std::cout << "system error: mutex or thread fail in getJobState\n" << std::endl;
        exit(1);
    }
}


void waitForJob(JobHandle job) {
    Job *job_ptr = (Job *) job;

    try {
        for (auto &thread: job_ptr->threads) {
            if (thread->std_thread.joinable()) {
                thread->std_thread.join();
            }
        }
    } catch (std::bad_alloc &e) {
        std::cout << "system error: allocation failed in waitForJob\n" << std::endl;
        exit(1);
    }catch (std::system_error &e) {
        std::cout << "system error: thread join fail in waitForJob\n" << std::endl;
        exit(1);
    }
}


void closeJobHandle(JobHandle job) {
    Job *job_ptr = (Job *) job;

    try {
        waitForJob(job);
        
        for (auto &thread: job_ptr->threads) {
            delete thread;
        }


        job_ptr->threads.clear();
        delete job_ptr;
    } catch (std::bad_alloc &e) {
        std::cout << "system error: allocation failed in closeJobHandle\n" << std::endl;
        exit(1);
    }
}





