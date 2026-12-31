#include <string.h> // For strlen(), strcmp(), strcpy()
#include "markov_chain.h"

#define MAX(X, Y) (((X) < (Y)) ? (Y) : (X))

#define EMPTY -1
#define BOARD_SIZE 100
#define LAST_CELL 100
#define MAX_SEQUENCE_LENGTH 60
#define DICE_MAX 6
#define NUM_OF_TRANSITIONS 20

/**
 * represents the transitions by ladders and snakes in the game
 * each tuple (x,y) represents a ladder from x to if x<y or a snake otherwise
 */
const int transitions[][2] = {{13, 4},
                              {85, 17},
                              {95, 67},
                              {97, 58},
                              {66, 89},
                              {87, 31},
                              {57, 83},
                              {91, 25},
                              {28, 50},
                              {35, 11},
                              {8,  30},
                              {41, 62},
                              {81, 43},
                              {69, 32},
                              {20, 39},
                              {33, 70},
                              {79, 99},
                              {23, 76},
                              {15, 47},
                              {61, 14}};

/**
 * struct represents a Cell in the game board
 */
typedef struct Cell {
    int number; // Cell number 1-100
    int ladder_to;  // ladder_to represents the jump of the ladder in case there is one from this square
    int snake_to;  // snake_to represents the jump of the snake in case there is one from this square
    //both ladder_to and snake_to should be -1 if the Cell doesn't have them
} Cell;

/** Error handler **/
static int handle_error(char *error_msg, MarkovChain **database)
{
    printf("%s", error_msg);
    if (database != NULL)
    {
        free_markov_chain(database);
    }
    return EXIT_FAILURE;
}


static int create_board(Cell *cells[BOARD_SIZE])
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        cells[i] = malloc(sizeof(Cell));
        if (cells[i] == NULL)
        {
            for (int j = 0; j < i; j++) {
                free(cells[j]);
            }
            handle_error(ALLOCATION_ERROR_MASSAGE,NULL);
            return EXIT_FAILURE;
        }
        *(cells[i]) = (Cell) {i + 1, EMPTY, EMPTY};
    }

    for (int i = 0; i < NUM_OF_TRANSITIONS; i++)
    {
        int from = transitions[i][0];
        int to = transitions[i][1];
        if (from < to)
        {
            cells[from - 1]->ladder_to = to;
        }
        else
        {
            cells[from - 1]->snake_to = to;
        }
    }
    return EXIT_SUCCESS;
}

/**
 * fills database
 * @param markov_chain
 * @return EXIT_SUCCESS or EXIT_FAILURE
 */
static int fill_database(MarkovChain *markov_chain)
{
    Cell* cells[BOARD_SIZE];
    if(create_board(cells) == EXIT_FAILURE)
    {
        return EXIT_FAILURE;
    }
    MarkovNode *from_node = NULL, *to_node = NULL;
    size_t index_to;
    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        add_to_database(markov_chain, cells[i]);
    }

    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        from_node = get_node_from_database(markov_chain,cells[i])->data;

        if (cells[i]->snake_to != EMPTY || cells[i]->ladder_to != EMPTY)
        {
            index_to = MAX(cells[i]->snake_to,cells[i]->ladder_to) - 1;
            to_node = get_node_from_database(markov_chain, cells[index_to])
                    ->data;
            add_node_to_counter_list(from_node, to_node, markov_chain);
        }
        else
        {
            for (int j = 1; j <= DICE_MAX; j++)
            {
                index_to = ((Cell*) (from_node->data))->number + j - 1;
                if (index_to >= BOARD_SIZE)
                {
                    break;
                }
                to_node = get_node_from_database(markov_chain, cells[index_to])
                        ->data;
                add_node_to_counter_list(from_node, to_node, markov_chain);
            }
        }
    }
    // free temp arr
    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        free(cells[i]);
    }
    return EXIT_SUCCESS;
}

/**
 * @param argc num of arguments
 * @param argv 1) Seed
 *             2) Number of sentences to generate
 * @return EXIT_SUCCESS or EXIT_FAILURE
 */
#define LAST_CELL 100
#define MAX_SEQUENCE_LENGTH 60

static void generate_all_sequences(MarkovChain *new_chain, int num_of_new_walks) {
    for (int i = 1; i <= num_of_new_walks; ++i) {

        MarkovNode *random_node = new_chain->database->first->data;
        //print_markov_node(random_node);
        printf("Random Walk %d: ", i);
        generate_random_sequence(new_chain, random_node, MAX_SEQUENCE_LENGTH);
        printf("\n");
    }
}

static bool ending_cell(void *data_ptr_void) {
    Cell *data_ptr = (Cell *) data_ptr_void;
    return data_ptr->number == LAST_CELL;
}

static int cell_compare(void *cell1, void *cell2) {
    Cell *cell1_char = (Cell *) cell1;
    Cell *cell2_char = (Cell *) cell2;

    if (cell1_char->number != cell2_char->number) {
        return cell1_char->number - cell2_char->number;
    }

    if (cell1_char->ladder_to != cell2_char->ladder_to) {
        return cell1_char->ladder_to - cell2_char->ladder_to;
    }

    if (cell1_char->snake_to != cell2_char->snake_to) {
        return cell1_char->snake_to - cell2_char->snake_to;
    }

    return 0;
}

static void *cell_copy(void *data_ptr_void) {
    char *data_ptr = (char *) data_ptr_void;
    char *new_markov_data = calloc(sizeof(Cell), 1);
    memcpy(new_markov_data, data_ptr, sizeof(Cell));
    if (!new_markov_data) {

        printf("failed to allocate for string\n");
        return NULL;
    }
    return new_markov_data;
}


static void print_cell_node(void *data_void) {
    Cell *data = (Cell *) data_void;

    if(data->number==LAST_CELL){
        printf("[%d]", data->number);
    }
    else if(data->ladder_to!=EMPTY){
        printf("[%d]-ladder to %d -> ", data->number,data->ladder_to);
    }

    else if(data->snake_to!=EMPTY){
        printf("[%d]-snake to %d -> ", data->number,data->snake_to);
    }
    else{
        printf("[%d] -> ", data->number);
    }


}


void print_markov_node(MarkovNode *markov_node) {
    MarkovNodeFrequency *freq_list = markov_node->frequencies_list;
    int list_length = markov_node->freq_size;

    printf("cell number: '[%d]'   freq_list is:  \n", ((Cell *) markov_node->data)->number);
    if (!freq_list) {
        printf("                      NULL");
    }
    for (int i = 0; i < list_length; ++i) {
        printf("                   ('[%d]' , %d) ladder is: %d snake is: %d \n", ((Cell *) (freq_list[i].markov_node->data))->number,
               freq_list[i].frequency,((Cell *) (freq_list[i].markov_node->data))->ladder_to,((Cell *) (freq_list[i].markov_node->data))->snake_to);
    }
    printf("\n\n");

}


void print_markov_chain(MarkovChain *chain) {
    printf("\n\n#####################chain print#####################\n");
    LinkedList *ll = chain->database;
    printf("list size is: %d\n", ll->size);
    Node *cur = ll->first;
    for (int i = 0; i < ll->size; ++i) {
        print_markov_node(cur->data);
        cur = cur->next;
    }
    printf("#####################chain print#####################\n\n");
}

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

#define NUMBER_BASE 10
#define ARGC_OPTION 3

int main(int argc, char *argv[]) {


    if (argc != ARGC_OPTION) {
        printf("Usage: incorrect args\n");
        return EXIT_FAILURE;
    }

    MarkovChain *new_chain = init_markov_chain(cell_compare,cell_copy,free,ending_cell,print_cell_node);


    unsigned int seed = strtol(argv[1], NULL, NUMBER_BASE);
    int num_of_new_walks = strtol(argv[2], NULL, NUMBER_BASE);

    srand(seed);



    if (fill_database(new_chain)) {
        MarkovChain *p = new_chain;
        MarkovChain **p2p = &p;
        free_markov_chain(p2p);
        printf("Error: failed to fill database\n");
        return EXIT_FAILURE;
    }
    //print_markov_chain(new_chain);
    generate_all_sequences(new_chain, num_of_new_walks);


    MarkovChain *p = new_chain;
    MarkovChain **p2p = &p;
    free_markov_chain(p2p);
    return EXIT_SUCCESS;
}
