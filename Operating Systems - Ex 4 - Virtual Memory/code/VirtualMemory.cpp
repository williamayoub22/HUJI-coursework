#include "VirtualMemory.h"
#include "PhysicalMemory.h"
#include <algorithm>

#define FRAME_SIZE PAGE_SIZE


/* ________________________ general functions ________________________ */
void write_zero_to_frame(uint64_t frame_number) {
    uint64_t frame_address = frame_number * FRAME_SIZE;
    for (word_t i = 0; i < PAGE_SIZE; i++) {
        PMwrite(frame_address + i, 0);
    }
}

bool is_frame_empty(uint64_t frame) {
    for (word_t i = 0; i < PAGE_SIZE; i++) {
        word_t value;
        PMread(frame * PAGE_SIZE + i, &value);
        if (value != 0) {
            return false;
        }
    }
    return true;
}

uint64_t get_offset_at_level(uint64_t virtual_address, uint64_t depth) {
    uint64_t page_index = virtual_address >> (OFFSET_WIDTH * (TABLES_DEPTH - depth));
    return page_index & (PAGE_SIZE - 1);
}

uint64_t get_virtual_address_from_page_number(uint64_t page_number) {
    return (page_number << OFFSET_WIDTH);
}

uint64_t get_address_from_depth_and_index(uint64_t virtual_address, word_t depth, word_t index) {
    // keep only bits for current depth
    uint64_t depth_mask = (PAGE_SIZE - 1) << (OFFSET_WIDTH * (TABLES_DEPTH - depth));
    uint64_t adjusted_virtual_address = virtual_address & ~depth_mask;
    // bits of the offset
    uint64_t shifted_offset = index << (OFFSET_WIDTH * (TABLES_DEPTH - depth));
    // concentrate
    return adjusted_virtual_address | shifted_offset;
}

uint64_t calculate_page_number(uint64_t virtual_address) {
    return virtual_address >> OFFSET_WIDTH;
}


/* ________________________ Frame Management ________________________ */
struct FrameInfo {
    /* Option 1 */
    word_t empty_frame = -1;
    word_t parent_frame = -1;
    word_t parent_index = -1;

    /* Option 2 */
    word_t largest_used_frame = 0;

    /* Option 3 */
    word_t max_dist = -1;
    word_t frame_max_dist = -1;
    uint64_t page_max_dist = -1;
    word_t parent_frame_max_dist_page = -1;
    word_t offset_in_parent_frame_max_dist_page = -1;
};


/* _______ STORE OPTION 1 _______*/
/*updates the first seen empty frame into FrameInfo*/
void store_empty_frame(FrameInfo &frame_info, word_t empty_frame) {
    frame_info.empty_frame = empty_frame;
    frame_info.parent_frame = -1; // Frame 0 has no parent
    frame_info.parent_index = -1; // Frame 0 has no parent index
}

/*updates the father of the empty frame*/
void store_parent_frame_if_empty(FrameInfo &frame_info, word_t current_frame, word_t index) {
    if (frame_info.empty_frame != -1 && frame_info.parent_frame == -1) {
        frame_info.parent_frame = current_frame;
        frame_info.parent_index = index;
    }
}

/* _______ STORE OPTION 2 _______*/
/*updates the max seen frame into FrameInfo*/
void store_max_used_frame(FrameInfo &frame_info, word_t frame) {
    frame_info.largest_used_frame = std::max(frame_info.largest_used_frame, frame);
}


/* _______ STORE OPTION 3 _______*/
/*update the page with the beset cyclic distance that is in memory into FrameInfo*/
void set_evicted_page(FrameInfo &frame_info, word_t current_frame, word_t next_frame, word_t page_to_swap_in,
                      uint64_t next_virtual_address, word_t index) {
    uint64_t page_number = calculate_page_number(next_virtual_address);

    word_t difference = abs(page_to_swap_in - page_number);
    word_t cyclical_distance = std::min((word_t) NUM_PAGES - difference, difference);

    if (cyclical_distance > frame_info.max_dist) {
        frame_info.max_dist = cyclical_distance;
        frame_info.page_max_dist = page_number;
        frame_info.frame_max_dist = next_frame;
        frame_info.parent_frame_max_dist_page = current_frame;
        frame_info.offset_in_parent_frame_max_dist_page = index;
    }
}


/* ____________________________ DFS for all info ____________________________*/
void dfs_helper(word_t current_frame, word_t depth, word_t constant_frame, word_t page_to_swap_in,
                FrameInfo &frame_info, uint64_t virtual_address) {
    // OPTION 2
    store_max_used_frame(frame_info, current_frame);

    // OPTION 1
    if (depth <= TABLES_DEPTH - 1 && is_frame_empty(current_frame) && current_frame != constant_frame) {
        store_empty_frame(frame_info, current_frame);
        return;
    }


    if (depth == TABLES_DEPTH) {
        return;
    }


    for (word_t i = 0; i < PAGE_SIZE; i++) {
        word_t next_frame;
        PMread(current_frame * PAGE_SIZE + i, &next_frame);


        if (next_frame != 0) {
            // OPTION 2 (for children)
            store_max_used_frame(frame_info, next_frame);
            // recursion
            uint64_t next_virtual_address = get_address_from_depth_and_index(virtual_address, depth, i);
            dfs_helper(next_frame, depth + 1, constant_frame, page_to_swap_in, frame_info, next_virtual_address);

            // OPTION 1 (for storing parent)
            store_parent_frame_if_empty(frame_info, current_frame, i);

            // OPTION 3
            if (depth == TABLES_DEPTH - 1) {
                set_evicted_page(frame_info, current_frame, next_frame, page_to_swap_in, next_virtual_address, i);
            }
        }
    }
}

FrameInfo dfs_find_frame_info(word_t current_frame, word_t constant_frame, word_t page_to_swap_in) {
    FrameInfo frame_info;
    dfs_helper(current_frame, 0, constant_frame, page_to_swap_in, frame_info, 0);
    return frame_info;
}


/* processes the DFS info that we found, and makes them useful according to the assignment*/
word_t find_suitable_frame(uint64_t virtual_address, const word_t cur_frame_number) {
    word_t page_to_swap_in = calculate_page_number(virtual_address);

    FrameInfo frame_info = dfs_find_frame_info(0, cur_frame_number, page_to_swap_in);

    // OPTION 1 - empty frame if found
    if (frame_info.empty_frame != -1) {
        // std::cout <<"empty = " <<frame_info.empty_frame << std::endl;
        PMwrite(frame_info.parent_frame * PAGE_SIZE + frame_info.parent_index, 0); // Remove reference
        return frame_info.empty_frame;
    }

    // OPTION 2 - unused frame if found
    if (frame_info.largest_used_frame + 1 < NUM_FRAMES) {
        // std::cout <<"unused = " << frame_info.largest_used_frame + 1 << std::endl;
        return frame_info.largest_used_frame + 1;
    }

    // OPTION 3 - Evicted frame
    word_t evicted_frame = frame_info.frame_max_dist;
    word_t evicted_page_number = frame_info.page_max_dist;
    word_t parent_frame = frame_info.parent_frame_max_dist_page;
    word_t offset = frame_info.offset_in_parent_frame_max_dist_page;

    // std::cout <<"evicted = " << evicted_frame << std::endl;
    PMevict(evicted_frame, evicted_page_number);
    PMwrite(parent_frame * PAGE_SIZE + offset, 0); // unlink parent
    return evicted_frame;
}

/* ________________________  ADDRESS TRAVERSAL________________________ */
/*this function traverses the tree and puts all the relevent levels into memory*/
uint64_t traverse_and_get_physical_address(uint64_t virtual_address) {
    word_t current_frame = 0;
    for (uint64_t depth = 0; depth < TABLES_DEPTH; depth++) {
        uint64_t offset = get_offset_at_level(virtual_address, depth);
        word_t next_frame = 0;
        PMread(current_frame * PAGE_SIZE + offset, &next_frame);

        if (next_frame == 0) {
            word_t new_frame = find_suitable_frame(virtual_address, current_frame);
            if (depth == TABLES_DEPTH - 1) {
                word_t page_to_restore = calculate_page_number(virtual_address);
                PMrestore(new_frame, page_to_restore);
            } else {
                write_zero_to_frame(new_frame);
            }
            PMwrite(current_frame * PAGE_SIZE + offset, new_frame);
            next_frame = new_frame;
        }

        current_frame = next_frame;
    }

    uint64_t offset = virtual_address & ((1 << OFFSET_WIDTH) - 1);
    return (current_frame * PAGE_SIZE) + offset;
}


/* ________________________  API FUNCTIONS _________________________ */
void VMinitialize() {
    write_zero_to_frame(0);
}


int VMread(uint64_t virtualAddress, word_t *value) {
    if (value == nullptr || virtualAddress >= (1ULL << VIRTUAL_ADDRESS_WIDTH)) {
        return 0;
    }
    uint64_t physical_address = traverse_and_get_physical_address(virtualAddress);
    PMread(physical_address, value);
    return 1;
}

int VMwrite(uint64_t virtualAddress, word_t value) {
    if (virtualAddress >= (1ULL << VIRTUAL_ADDRESS_WIDTH)) {
        return 0;
    }
    uint64_t physical_address = traverse_and_get_physical_address(virtualAddress);
    PMwrite(physical_address, value);
    return 1;
}

/*final2*/