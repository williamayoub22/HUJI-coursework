#include "markov_chain.h"

#define ADD_TO_DATABASE_ALLOCATION_ERR NULL
#define DATABASE_NODE_NOT_FOUND_ERR NULL
#define FREQ_NODE_NOT_FOUND_ERR NULL
#define INITIAL_FREQUENCY 0
#define FREQ_LIST_ALLOCATION_ERR 0
#define INITIAL_FREQ_LIST_CAP 1000
#define FREQ_LIST_CAP_INCREASE 3
#define ASCII_DOT 46


#include <assert.h>

int ending_data(MarkovNode *m_Node) {
    return m_Node->frequencies_list == NULL;
}

Node *add_to_database(MarkovChain *markov_chain, void *data_ptr) {
    // create markov node
    MarkovNode *new_markov_node = calloc(sizeof(MarkovNode), 1);
    if (!new_markov_node) {
        printf("Allocation failure: failed to allocate for markov node\n");
        return ADD_TO_DATABASE_ALLOCATION_ERR;
    }

    void *new_markov_data = markov_chain->copy_func(data_ptr);

    if (!new_markov_data) {
        free(new_markov_node);
        printf("Allocation failure: failed to allocate for string\n");
        return ADD_TO_DATABASE_ALLOCATION_ERR;
    }
    new_markov_node->data = new_markov_data;

    new_markov_node->frequencies_list = NULL;
    if (!(markov_chain->is_last(new_markov_node->data))) {

    MarkovNodeFrequency *new_markov_frq_list = calloc(sizeof(MarkovNodeFrequency), INITIAL_FREQ_LIST_CAP);
    if (!new_markov_frq_list) {
            free(new_markov_node);
            markov_chain->free_data(new_markov_data);
            printf("Allocation failure: failed to allocate for freq list\n");
            return ADD_TO_DATABASE_ALLOCATION_ERR;
        }
        new_markov_node->frequencies_list = new_markov_frq_list;
    }



    new_markov_node->freq_size = 0;
    new_markov_node->frq_cap = INITIAL_FREQ_LIST_CAP;

    //add markov node to linked list and check for error
    //add fails when it returns 1
    if (add(markov_chain->database, new_markov_node)) {
        if (new_markov_node->frequencies_list) {
            free(new_markov_node->frequencies_list);
        }
        free (new_markov_node);
        printf("Allocation failure: failed to allocate for ll node\n");
        return ADD_TO_DATABASE_ALLOCATION_ERR;
    }
    //ll stands for linked list
    Node *last_elem_ptr = markov_chain->database->last;
    return last_elem_ptr;
}

Node *get_node_from_database(MarkovChain *markov_chain, void *data_ptr) {
    int list_length = markov_chain->database->size;
    Node *cur_node = markov_chain->database->first;

    for (int i = 0; i < list_length; ++i) {
        if (markov_chain->comp_func(data_ptr, cur_node->data->data) == 0) {
            return cur_node;
        }
        cur_node = cur_node->next;
    }
    return DATABASE_NODE_NOT_FOUND_ERR;
}

MarkovNodeFrequency *
get_freq_struct_from_list(MarkovChain *markov_chain, MarkovNode *first_node, MarkovNode *second_node) {
    MarkovNodeFrequency *freq_list = first_node->frequencies_list;
    void *word2 = second_node->data;
    int list_length = first_node->freq_size;
    for (int i = 0; i < list_length; ++i) {

        if (markov_chain->comp_func(freq_list[i].markov_node->data, word2) == 0) {
            return freq_list + i;
        }
    }
    return FREQ_NODE_NOT_FOUND_ERR;
}

int resize_freq_list(MarkovNode *markov_node) {
    MarkovNodeFrequency *freq_list = markov_node->frequencies_list;
    int *list_length = &(markov_node->freq_size);
    int *list_cap = &(markov_node->frq_cap);

    if (*list_length == *list_cap) {
        *list_cap = *list_cap + FREQ_LIST_CAP_INCREASE;

        MarkovNodeFrequency *safe_reallocation = realloc(freq_list, sizeof(MarkovNodeFrequency) * *list_cap);

        //printf("safe realloc %p\n",safe_reallocation);

        if (!safe_reallocation) {
            printf("Allocation failure: freq list reallocation FAILED\n");
            return FREQ_LIST_ALLOCATION_ERR;
        }

        markov_node->frequencies_list = safe_reallocation;
    }
    return 1;
}

MarkovNodeFrequency *create_freq_node(MarkovNode *first_node, MarkovNode *second_node) {

    MarkovNodeFrequency *freq_list = first_node->frequencies_list;
    int list_length = first_node->freq_size;

    MarkovNodeFrequency new_freq_node = {.markov_node=second_node, .frequency=INITIAL_FREQUENCY};
    freq_list[list_length] = new_freq_node;
    first_node->freq_size = first_node->freq_size + 1;
    return freq_list + first_node->freq_size - 1;
}


bool add_node_to_counter_list(MarkovNode *first_node, MarkovNode *second_node, MarkovChain *markov_chain) {

    if (ending_data(first_node)) {
        return true;
    }

    if (!resize_freq_list(first_node)) {
        return false;
    }

    MarkovNodeFrequency *found_freq = get_freq_struct_from_list(markov_chain, first_node, second_node);
    if (!found_freq) {
        found_freq = create_freq_node(first_node, second_node);
        if (!found_freq) {

            return false;
        }

    }

    (found_freq->frequency)++;
    //assert(1==0);
    return true;
}


void free_markov_node(MarkovChain *markov_chain, MarkovNode *markov_node) {
    markov_chain->free_data(markov_node->data);
    free(markov_node->frequencies_list);
    free(markov_node);
}


void free_markov_chain(MarkovChain **ptr_chain) {
    LinkedList *ll = (*ptr_chain)->database;
    Node *cur = ll->first;
    Node *temp = ll->first;


    for (int i = 0; i < ll->size; ++i) {
        free_markov_node(*ptr_chain, cur->data);
        temp = cur->next;
        free(cur);//free node
        cur = temp;
    }
    free((*ptr_chain)->database);
    free(*ptr_chain);
}


int get_random_number(int max_number) {
    return rand() % max_number;
}


MarkovNode *get_very_first_random_node(MarkovChain *markov_chain) {
    int random = get_random_number(markov_chain->database->size);
    Node *cur = markov_chain->database->first;
    for (int i = 0; i < random; ++i) {
        cur = cur->next;
    }
    return cur->data;
}

MarkovNode *get_first_random_node(MarkovChain *markov_chain) {
    MarkovNode *random = get_very_first_random_node(markov_chain);
    while (ending_data(random)) {
        random = get_very_first_random_node(markov_chain);
    }
    return random;
}


MarkovNode *get_the_ith_freq_node(MarkovNode *node1, int i) {
    int sum = 0;
    for (int j = 0; j < node1->freq_size; ++j) {
        sum += node1->frequencies_list[j].frequency;
        if (sum > i) {
            return node1->frequencies_list[j].markov_node;
        }
    }
    printf("get_the_ith_freq_node RETURN ERRRORORORORORORORO");
    return NULL;
}

int total_number_of_freqs(MarkovNode *node1) {
    int sum = 0;
    for (int i = 0; i < node1->freq_size; ++i) {
        sum += node1->frequencies_list[i].frequency;
    }
    return sum;
}

MarkovNode *get_next_random_node(MarkovNode *state_struct_ptr) {
    int tot = total_number_of_freqs(state_struct_ptr);
    int rand = get_random_number(tot);
    return get_the_ith_freq_node(state_struct_ptr, rand);
}

//void remove_warnings(MarkovChain *markov_chain);

void generate_random_sequence(MarkovChain *markov_chain, MarkovNode *first_node, int max_length) {
    //remove_warnings(markov_chain);

    for (int i = 0; i < max_length; ++i) {
        if (i != max_length - 1) {
            markov_chain->print_func(first_node->data);
        } else {
            markov_chain->print_func(first_node->data);
        }
        if(i!=max_length-1){
        first_node = get_next_random_node(first_node);
        }
        if (ending_data(first_node)) {


            markov_chain->print_func(first_node->data);
            break;
        }
    }
}

//void remove_warnings(MarkovChain *markov_chain) {
//    ////////////////////////////////////////////
//    /*this is a temp solution for removing
//     * generate_random_sequence(MarkovChain *markov_chain
//     * WARNING*/
//    ////////////////////////////////////////
//    if (markov_chain->database->size < 0) {
//        printf("this never happens");
//    }
//}






