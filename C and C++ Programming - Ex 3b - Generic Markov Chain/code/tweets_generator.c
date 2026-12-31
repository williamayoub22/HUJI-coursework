#include "markov_chain.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


#define MAX_WORD_LENGTH 101
#define MAX_LINE_LENGTH 1001
#define MAX_WORDS_IN_GENERATED_TWEET 20

#define ARGC_OPTION1 4
#define ARGC_OPTION2 5
#define NUMBER_BASE 10
#define ASCII_DOT 46

#define FILL_ERROR 0

//bool ending_word(void *data_ptr_void) {
//    char *data_ptr = (char *) data_ptr_void;
//    if (*(strlen(data_ptr) + data_ptr - 1) == ASCII_DOT) {
//        return true;
//    }
//    return false;
//}




static int num_of_words(char *char_in_line) {
    int true_spaces = 0;
    int prev_space = 0; //1 if there was a prev space otherwise 0
    while (*char_in_line != '\n' && *char_in_line != '\0') {
        if (*char_in_line != ' ') {
            if (prev_space == 0) {
                prev_space = 1;
                true_spaces++;
            }

        } else {
            prev_space = 0;
        }
        char_in_line++;
    }

    return true_spaces;
}

static void read_doubles(char *full_line, char *word1, char *word2, char *rest_of_line) {
    /*this function reads a line:
     * word1: first word in line
     * word2: second word in line
     * rest_of_line: rest of the line(without word1 and word2)
    */

    sscanf(full_line, "%s %s %[^\n]\n", word1, word2, rest_of_line);

}

//void ending_words_point_null(Node *node1, char *word) {
//    if (ending_word(word)) {
//        if (node1->data->frequencies_list!=NULL) {
//
//            free(node1->data->frequencies_list);
//            node1->data->frequencies_list = NULL;
//        }
//    }
//}

static int fill_word_doubles(MarkovChain *markov_chain, char *word1, char *word2) {
    // return 1 if success else 0

    Node *node1 = get_node_from_database(markov_chain, word1);
    if (!node1) { //node not found
        node1 = add_to_database(markov_chain, word1);
        if (!node1) {
            // failed to create node
            return FILL_ERROR;
        }

    }

    Node *node2 = get_node_from_database(markov_chain, word2);
    if (!node2) { //node not found
        node2 = add_to_database(markov_chain, word2);
        if (!node2) {
            // failed to create node
            return FILL_ERROR;
        }
    }

    //if word 1 is ending word point it to null
    //ending_words_point_null(node1, word1);
    //if word 2 is ending word point it to null
    //ending_words_point_null(node2, word2);


    // add_node_to_counter_list(knows about ending words) check if failed
    if (!add_node_to_counter_list(node1->data, node2->data, markov_chain)) {
        return FILL_ERROR;
    }


    return 1;
}

static int fill_single_word(MarkovChain *markov_chain, char *word1) {
    // return 1 if success else 0

    Node *node1 = get_node_from_database(markov_chain, word1);
    if (!node1) { //node not found
        node1 = add_to_database(markov_chain, word1);
        if (!node1) {
            // failed to create node
            return FILL_ERROR;
        }

        //if word 1 is ending word point it to null
        //ending_words_point_null(node1, word1);

    }

    return 1;
}

static int
fill_line(MarkovChain *markov_chain, char *line, char *word1, char *word2, char *rest_of_line, int *words_read,
          int words_to_read) {
    int num_of_word_doubles = num_of_words(line) - 1;

    if (num_of_word_doubles == 0) {
        //if its a line of one word
        read_doubles(line, word1, word2, rest_of_line);
        fill_single_word(markov_chain, word1);
        (*words_read)++;
    }

    for (int i = 0; i < num_of_word_doubles; ++i) {

        read_doubles(line, word1, word2, rest_of_line);

        if (*words_read == words_to_read - 1) {
            if (!fill_word_doubles(markov_chain, word1, word2)) {

                return FILL_ERROR;
            }

        } else if (!fill_word_doubles(markov_chain, word1, word2)) {
            return FILL_ERROR;
        }

        if (i == 0) {
            (*words_read) += 2;
        } else {
            (*words_read)++;
        }

        if (*words_read == words_to_read) {
            return 1;
        }
        strcat(word2, " ");
        strcat(word2, rest_of_line);
        strcpy(line, word2);

        //if we reach the num of words the user wants to read
        //we need to quit. the -1 is because we read doubles

    }

    return 1;
}

static int fill_database(FILE *fp, int words_to_read, MarkovChain *markov_chain) {
    char line[MAX_LINE_LENGTH];
    char word1[MAX_WORD_LENGTH];
    char word2[MAX_LINE_LENGTH];
    char rest_of_line[MAX_LINE_LENGTH];

    int words_read = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        //if we reach the num of words the user wants to read
        //we need to quit. the -1 is because we read doubles

        if (!fill_line(markov_chain, line, word1, word2, rest_of_line, &words_read, words_to_read)) {
            return FILL_ERROR;
        }

        if (words_read == words_to_read) {
            break;
        }

    }

    return 1;
}


static void generate_all_sequences(MarkovChain *new_chain, int num_of_new_tweets) {
    for (int i = 1; i <= num_of_new_tweets; ++i) {
        MarkovNode *random_node = get_first_random_node(new_chain);
        //print_markov_node(random_node);
        printf("Tweet %d: ", i);
        generate_random_sequence(new_chain, random_node, MAX_WORDS_IN_GENERATED_TWEET);
        printf("\n");
    }
}

/*################### generic -> char functions ###################*/
static bool ending_word(void *data_ptr_void) {
    char *data_ptr = (char *) data_ptr_void;
    if (*(strlen(data_ptr) + data_ptr - 1) == ASCII_DOT) {
        return true;
    }
    return false;
}

static int string_compare(void *word1, void *word2) {
    char *char_word1 = (char *) word1;
    char *char_word2 = (char *) word2;
    return strcmp(char_word1, char_word2);
}

static void *string_copy(void *data_ptr_void) {
    char *data_ptr = (char *) data_ptr_void;
    int data_len = (int) strlen(data_ptr) + 1;
    char *new_markov_data = calloc(sizeof(char), data_len);
    strcpy(new_markov_data, data_ptr);
    if (!new_markov_data) {

        //printf("Allocation failure: failed to allocate for string\n");
        return NULL;
    }
    return new_markov_data;
}

static void print_char_node(void *data) {
    printf("%s ", (char *) data);
}

//bool test(void *) {
//    return true;
//}


//void print_markov_node(MarkovNode *markov_node) {
//    MarkovNodeFrequency *freq_list = markov_node->frequencies_list;
//    int list_length = markov_node->freq_size;
//
//    printf("node name: '%s'   freq_list is:  \n", (char*)(markov_node->data));
//    if (!freq_list) {
//        printf("                      NULL");
//    }
//    for (int i = 0; i < list_length; ++i) {
//        printf("                   ('%s' , %d) \n", (char*)(freq_list[i].markov_node->data), freq_list[i].frequency);
//    }
//    printf("\n\n");
//
//}



//void print_markov_chain(MarkovChain *chain) {
//    printf("\n\n#####################chain print#####################\n");
//    LinkedList *ll = chain->database;
//    printf("list size is: %d\n", ll->size);
//    Node *cur = ll->first;
//    for (int i = 0; i < ll->size; ++i) {
//        print_markov_node(cur->data);
//        cur = cur->next;
//    }
//    printf("#####################chain print#####################\n\n");
//}

static MarkovChain *init_markov_chain(markov_data_compare_func cmp, markov_data_copy_func cpy, markov_data_free_func fre,
                                markov_data_is_last_func lst, markov_data_print_func prt) {
    LinkedList *ll = calloc(sizeof(LinkedList), 1);
    if (!ll){
        return NULL;
    }
    MarkovChain *new_chain = calloc(sizeof(MarkovChain), 1);
    if (!new_chain){
        free(ll);
        return NULL;
    }
    ll->first=NULL;
    ll->last=NULL;
    ll->size=0;
    new_chain->database=ll;
    new_chain->copy_func=cpy;
    new_chain->comp_func=cmp;
    new_chain->is_last=lst;
    new_chain->free_data=fre;
    new_chain->print_func=prt;
    return new_chain;
}

typedef bool (*markov_data_is_last_func)(void *);

int main(int argc, char *argv[]) {

    /*-------ARGS--------*/
    if (argc != ARGC_OPTION1 && argc != ARGC_OPTION2) {
        printf("Usage: incorrect args");
        return EXIT_FAILURE;
    }

    MarkovChain *new_chain = init_markov_chain(string_compare,string_copy,free,ending_word,print_char_node);

    unsigned int seed = strtol(argv[1], NULL, NUMBER_BASE);
    int num_of_new_tweets = strtol(argv[2], NULL, NUMBER_BASE);
    char *text_corpus = argv[3];
    int word_to_read = -1;
    if (argc == ARGC_OPTION2) {
        word_to_read = strtol(argv[4], NULL, NUMBER_BASE);
    }

    srand(seed);
    FILE *read_file = fopen(text_corpus, "r");
    if (!read_file) {
        printf("Error: reading file failed");
        return EXIT_FAILURE;
    }

    if (!fill_database(read_file, word_to_read, new_chain)) {
        printf(ALLOCATION_ERROR_MASSAGE);
        MarkovChain *p = new_chain;
        MarkovChain **p2p = &p;
        free_markov_chain(p2p);
        printf("Error: failed to fill database");
        return EXIT_FAILURE;
    }

    //print_markov_chain(&new_chain);
    generate_all_sequences(new_chain, num_of_new_tweets);
    //print_markov_node(get_node_from_database(&new_chain,"with")->data);

    MarkovChain *p = new_chain;
    MarkovChain **p2p = &p;
    free_markov_chain(p2p);
    fclose(read_file);
    //printf("\n*********END*********\n");
    return EXIT_SUCCESS;
}

