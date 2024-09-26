/**
 * Copyright (c) 2024 MIT License by 6.106 Staff
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 **/

#include "my_utils.h"
#include "../utils/utils.h"

static const uint64_t masks[] = {0xFFFFFFFF00000000, 0x00000000FFFFFFFF, 0xFFFF0000FFFF0000, 
                                 0x0000FFFF0000FFFF, 0xFF00FF00FF00FF00, 0x00FF00FF00FF00FF, 
                                 0xF0F0F0F0F0F0F0F0, 0x0F0F0F0F0F0F0F0F, 0xCCCCCCCCCCCCCCCC,
                                 0x3333333333333333, 0xAAAAAAAAAAAAAAAA, 0x5555555555555555};

// Weirdly better without __attribute__((always_inline))
inline void reverse_endian(uint64_t *A) {
  // 32-bit swap
  *A = ((*A & masks[1]) << 32) | ((*A & masks[0]) >> 32);

  // 16-bit swap
  *A = ((*A & masks[3]) << 16) | ((*A & masks[2]) >> 16);

  // 8-bit swap
  *A = ((*A & masks[5]) << 8) | ((*A & masks[4]) >> 8);
}

// Rotates a 64-bit integer to the left by shift_amt bits; A is a pointer to that integer
inline void rotate_row(uint64_t *A, const uint32_t shift_amt) {
  assert(0 < shift_amt && shift_amt < 64);
  *A = (*A << shift_amt) | (*A >> (64 - shift_amt));
}

// Rotates each column c of A downwards by c+1 using divide-and-conquer
inline void rotate_cols(uint64_t A[64]) {
  uint64_t B[64]; // scratch space

  // emulate downward rotations by rotating up or down equivalent amount

  // rotate the last half of the columns up 32 positions (cyclically)
  for (int j = 0; j < 32; j++) {
    B[j] = (A[j] & masks[0]) | (A[j+32] & masks[1]);
    B[j+32] = (A[j+32] & masks[0]) | (A[j] & masks[1]);
  }

  // rotate 16 positions (with cyclic swaps)
  for (int j = 0; j < 16; j++) {
    uint64_t temp = B[j+48];
    B[j+48] = (B[j+48] & masks[2]) | (B[j+32] & masks[3]);
    B[j+32] = (B[j+32] & masks[2]) | (B[j+16] & masks[3]);
    B[j+16] = (B[j+16] & masks[2]) | (B[j] & masks[3]);
    B[j] = (B[j] & masks[2]) | (temp & masks[3]);
  }

  // rotate 8 positions (with cyclic swaps)
  for (int j = 0; j < 8; j++) {
    uint64_t temp = B[j+56];
    B[j+56] = (B[j+56] & masks[4]) | (B[j+48] & masks[5]);
    B[j+48] = (B[j+48] & masks[4]) | (B[j+40] & masks[5]);
    B[j+40] = (B[j+40] & masks[4]) | (B[j+32] & masks[5]);
    B[j+32] = (B[j+32] & masks[4]) | (B[j+24] & masks[5]);
    B[j+24] = (B[j+24] & masks[4]) | (B[j+16] & masks[5]);
    B[j+16] = (B[j+16] & masks[4]) | (B[j+8] & masks[5]);
    B[j+8] = (B[j+8] & masks[4]) | (B[j] & masks[5]);
    B[j] = (B[j] & masks[4]) | (temp & masks[5]);
  }

  // rotate 4 positions  
  A[0] = (B[0] & masks[6]) | (B[60] & masks[7]);
  A[1] = (B[1] & masks[6]) | (B[61] & masks[7]);
  A[2] = (B[2] & masks[6]) | (B[62] & masks[7]);
  A[3] = (B[3] & masks[6]) | (B[63] & masks[7]);
  for (int j = 4; j < 64; j++) {
    A[j] = (B[j] & masks[6]) | (B[j-4] & masks[7]);
  }

  // rotate 2 positions
  B[0] = (A[0] & masks[8]) | (A[62] & masks[9]);
  B[1] = (A[1] & masks[8]) | (A[63] & masks[9]);
  for (int j = 2; j < 64; j++) {
    B[j] = (A[j] & masks[8]) | (A[j-2] & masks[9]);
  }

  // rotate 1 position
  // also rotate every column 1 extra position
  A[0] = (B[63] & masks[10]) | (B[62] & masks[11]);
  A[1] = (B[0] & masks[10]) | (B[63] & masks[11]);
  for (int j = 2; j < 64; j++) {
    A[j] = (B[j-1] & masks[10]) | (B[j-2] & masks[11]);
  }
}

// Rotates a 64x64 bit matrix
inline void rotate_submatrix(uint64_t matrix[64]) {
  // row-column-row algorithm

  // reverse bytes in each row, and rotate row r left by r+1
  for (uint32_t i = 0; i < 63; i++) {  // skip last row
    uint64_t* row = &matrix[i];
    reverse_endian(row);
    rotate_row(row, i+1);
  }
  reverse_endian(&matrix[63]);

  // rotate col c down by c+1
  rotate_cols(matrix);

  // rotate row r left by r, and reverse bytes in each row
  reverse_endian(&matrix[0]);
  for (uint32_t i = 1; i < 64; i++) {  // skip first row
    uint64_t* row = &matrix[i];
    rotate_row(row, i);
    reverse_endian(row);
  }
}

inline void rotate_all_blocks(uint64_t *img_64, const bits_t N, uint32_t num_blocks) {
  // TODO: alter rotate_submatrix to rotate blocks in place

  uint64_t block_to_rotate[64];
  uint32_t row_increment = 63 * num_blocks;

  for (int i = 0; i < num_blocks; i += 1) {  // row: incrementing by 64*num_blocks brings to next section vertically
    for (int j = 0; j < num_blocks; j++) {  // col: incrementing by 1 brings to next section horizontally
      copy_block(img_64, block_to_rotate, num_blocks, 1); 
      rotate_submatrix(block_to_rotate);
      copy_block(block_to_rotate, img_64, 1, num_blocks);

      img_64 += 1;
    }
    img_64 += row_increment;
  }
}

inline void copy_block(uint64_t* start_loc, uint64_t* end_loc, uint32_t start_offset, uint32_t end_offset) {
  /*
  Copies from start_loc to end_loc. The offets represent the distance between rows in memory in 64 bit increments.
  For example, in an array of 64 bits they are only 1 apart, whereas in matrix they are num_blocks apart.
  */
  
  for (int k = 0; k < 64; k++) {
    *end_loc = *start_loc;
    start_loc += start_offset;
    end_loc += end_offset;
  }
}

void prefetch_from_cache(uint64_t* img_64, bits_t N, uint32_t num_blocks, uint32_t start_row, uint32_t start_col, uint32_t row_width, uint32_t col_height) {
  /**
   * Prefetches the given row for the 4 corresponding blocks.
   * 
   */

  // keep track of top left corner
  uint32_t end_row = start_row + row_width, end_col = start_col + col_height;
  uint32_t next_start_row = start_col;
  uint32_t next_start_col = N - end_row;
  uint32_t next_end_row = end_col;
  uint32_t next_end_col = N - start_row;

  // appropriate cache lines from each quadrant
  for (uint32_t quadrant = 0; quadrant < 4; ++quadrant) {
    uint64_t* fetch_loc = img_64 + (num_blocks * start_row) + start_col / 64;
    
    for (uint32_t blocks_fetched = 0; blocks_fetched < row_width; ++blocks_fetched) {
      __builtin_prefetch(fetch_loc, 0, 3);
      fetch_loc += 8; // fetch loc is 8 bytes and cache lines hold 64 bytes

    }

    // update to next part of quadrant
    start_col = next_start_col;
    start_row = next_start_row;
    end_col = next_end_col;
    end_row = next_end_row;

    next_start_row = start_col;
    next_start_col = N - end_row;
    next_end_row = end_col;
    next_end_col = N - start_row;

  }

}

