// OS 2025 EX1
#include "memory_latency.h"
#include "measure.h"
#include <iostream>
#include <cstdint>
#include <cmath>
#include <stdexcept>
#define GALOIS_POLYNOMIAL ((1ULL << 63) | (1ULL << 62) | (1ULL << 60) | (1ULL << 59))
#define VALID_ARG_COUNT 4
#define ERROR_EXIT_CODE -1


/**
 * Converts the struct timespec to time in nano-seconds.
 * @param t - the struct timespec to convert.
 * @return - the value of time in nano-seconds.
 */
uint64_t nanosectime(struct timespec t)
{
	//  Your code here
    // ull is used for unsigned int.
    return t.tv_sec * 1000000000ull + t.tv_nsec;
}


/**
 * generate random number.
 * @param arr_size - arr_size as seed.
 * @return - rand value.
 */
uint64_t generate_random_number(uint64_t arr_size) {
    srand(arr_size); // Seed 
    return (uint64_t)rand(); 
}


/**
* Measures the average latency of accessing a given array in a sequential order.
* @param repeat - the number of times to repeat the measurement for and average on.
* @param arr - an allocated (not empty) array to preform measurement on.
* @param arr_size - the length of the array arr.
* @param zero - a variable containing zero in a way that the compiler doesn't "know" it in compilation time.
* @return struct measurement containing the measurement with the following fields:
*      double baseline - the average time (ns) taken to preform the measured operation without memory access.
*      double access_time - the average time (ns) taken to preform the measured operation with memory access.
*      uint64_t rnd - the variable used to randomly access the array, returned to prevent compiler optimizations.
*/
struct measurement measure_sequential_latency(uint64_t repeat, array_element_t* arr, uint64_t arr_size, uint64_t zero)
{
    repeat = arr_size > repeat ? arr_size:repeat; // Make sure repeat >= arr_size

    // Baseline measurement:
    struct timespec t0;
    timespec_get(&t0, TIME_UTC);
    register uint64_t rnd=12345;
    for (register uint64_t i = 0; i < repeat; i++)
    {
        register uint64_t index = (rnd*zero + i) % arr_size;
        rnd ^= index & zero;
        rnd = (rnd >> 1) ^ ((0-(rnd & 1)) & GALOIS_POLYNOMIAL);  // Advance rnd pseudo-randomly (using Galois LFSR)
    }
    struct timespec t1;
    timespec_get(&t1, TIME_UTC);

    // Memory access measurement:
    struct timespec t2;
    timespec_get(&t2, TIME_UTC);
    rnd=(rnd & zero) ^ 12345;
    for (register uint64_t i = 0; i < repeat; i++)
    {
        register uint64_t index = (rnd*zero + i) % arr_size;
        rnd ^= arr[index] & zero;
        rnd = (rnd >> 1) ^ ((0-(rnd & 1)) & GALOIS_POLYNOMIAL);  // Advance rnd pseudo-randomly (using Galois LFSR)
    }
    struct timespec t3;
    timespec_get(&t3, TIME_UTC);

    // Calculate baseline and memory access times:
    double baseline_per_cycle=(double)(nanosectime(t1)- nanosectime(t0))/(repeat);
    double memory_per_cycle=(double)(nanosectime(t3)- nanosectime(t2))/(repeat);
    struct measurement result;

    result.baseline = baseline_per_cycle;
    result.access_time = memory_per_cycle;
    result.rnd = rnd;
    return result;
}

/**
 * given an array size and repeat it allocates an array of the given size
 * and measures both seq acess and random access to that allocated array
 */
bool allocate_and_measure(uint64_t mem_size,uint64_t repeat, const uint64_t zero){
    //arr_size and alloc_size make sure that
    //the allocation is a mult of sizeof(array_element_t)
    uint64_t arr_size = (mem_size/sizeof(array_element_t));
    uint64_t alloc_size = arr_size  * sizeof(array_element_t);
    // allocate and fill an array
    array_element_t* arr =(array_element_t*) malloc(alloc_size);
	if(!arr){
		return false;
	}
    for(uint64_t i = 0; i < arr_size ; i++){
        arr[i] = generate_random_number(arr_size);
    }
    //measure
    measurement m_rand = measure_latency(repeat, arr, arr_size, zero);
    measurement m_seq = measure_sequential_latency(repeat, arr, arr_size, zero);
    //offset
    double rand_offset = m_rand.access_time - m_rand.baseline;
    double seq_offset = m_seq.access_time - m_seq.baseline;

    std::cout << mem_size << "," << rand_offset << "," << seq_offset << std::endl;
    free(arr);
	return true;
}


/**
 * checks for valid arguments
 *              ...
 *              ...
 *              ...
 */
bool is_valid_input(int argc, char* argv[]){
    if(argc != VALID_ARG_COUNT){
        return false;
    }

	try{
		double max_size = std::stod(argv[1]); 
		float factor = std::stof(argv[2]);       
		double repeat = std::stod(argv[3]);   

	
		if(max_size<100 || (max_size - floor(max_size))!=0){
		   return false;
		}

		if(factor<=1){
			return false;
		}

		if(repeat<=0 || (repeat - floor(repeat))!=0){
			return false;
		}
	
		return true;
		
		
	}catch(const std::invalid_argument& e){
		return false;
	}

}

/**
 * Runs the logic of the memory_latency program. Measures the access latency for random and sequential memory access
 * patterns.
 * Usage: './memory_latency max_size factor repeat' where:
 *      - max_size - the maximum size in bytes of the array to measure access latency for.
 *      - factor - the factor in the geometric series representing the array sizes to check.
 *      - repeat - the number of times each measurement should be repeated for and averaged on.
 * The program will print output to stdout in the following format:
 *      mem_size_1,offset_1,offset_sequential_1
 *      mem_size_2,offset_2,offset_sequential_2
 *              ...
 *              ...
 *              ...
 */
int main(int argc, char* argv[])
{

	if(!is_valid_input(argc,  argv)){
		std::cerr << "Error. invalid args."<< std::endl;
		return ERROR_EXIT_CODE;
	}
	// zero==0, but the compiler doesn't know it. Use as the zero arg of measure_latency and measure_sequential_latency.
	struct timespec t_dummy;
	timespec_get(&t_dummy, TIME_UTC);
	const uint64_t zero = nanosectime(t_dummy) > 1000000000ull ? 0 : nanosectime(t_dummy);

	uint64_t max_size = std::stoull(argv[1]);
	float factor = std::stof(argv[2]);    
	uint64_t repeat = std::stoull(argv[3]);     

	for (uint64_t mem_size = 100; mem_size <= max_size; mem_size = ceil(factor * mem_size)) {
		if(!allocate_and_measure(mem_size, repeat, zero)){
			std::cerr << "Error. malloc failed to alloc an array"<< std::endl;
			return ERROR_EXIT_CODE;
		}
	}

   
    return 0;
}