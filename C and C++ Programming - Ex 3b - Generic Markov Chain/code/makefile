CC = gcc
#CXX_FLAGS = -Wall -Wextra -Wvla -std=c99
CXX_FLAGS =
snakes: snakes_and_ladders.o markov_chain.o linked_list.o
	${CC} ${CXX_FLAGS} snakes_and_ladders.o markov_chain.o linked_list.o -o snakes

snakes_and_ladders.o: snakes_and_ladders.c markov_chain.h linked_list.h
	${CC} ${CXX_FLAGS} -c snakes_and_ladders.c

tweets: tweets_generator.o markov_chain.o linked_list.o
	${CC} ${CXX_FLAGS} tweets_generator.o markov_chain.o linked_list.o -o tweets

tweets_generator.o: tweets_generator.c markov_chain.h linked_list.h
	${CC} ${CXX_FLAGS} -c tweets_generator.c

markov_chain.o: markov_chain.c markov_chain.h linked_list.h
	${CC} ${CXX_FLAGS} -c markov_chain.c

linked_list.o: linked_list.c linked_list.h
	${CC} ${CXX_FLAGS} -c linked_list.c

