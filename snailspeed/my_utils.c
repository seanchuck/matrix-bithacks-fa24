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
inline uint64_t reverse_endian(uint64_t A) {
  uint64_t output;

  // 32-bit swap
  output = ((A & masks[1]) << 32) | ((A & masks[0]) >> 32);

  // 16-bit swap
  output = ((output & masks[3]) << 16) | ((output & masks[2]) >> 16);

  // 8-bit swap
  output = ((output & masks[5]) << 8) | ((output & masks[4]) >> 8);

  return output;
}

// Rotates a 64-bit integer to the left by shift_amt bits; A is a pointer to that integer
__attribute__((always_inline)) void rotate_row(uint64_t* restrict A, const uint32_t shift_amt) {
  // avoid shifting by 64 because it's undefined behavior
  int left_shift = shift_amt & 63;
  int right_shift = (64 - shift_amt) & 63;
  *A = (*A << left_shift) | (*A >> right_shift);
}

// Rotates each column c of A downwards by c+1 using divide-and-conquer
__attribute__((always_inline)) void rotate_cols(uint64_t* restrict A) {
  uint64_t B[64]; // scratch space

  // rotate upwards instead of downwards to save a rotation

  // emulate upward rotations by rotating up or down equivalent amounts

  // rotate the last half of the columns up 32 positions (cyclically)
  for (int j = 0; j < 32; j++) {
    B[j] = (A[j] & masks[1]) | (A[j+32] & masks[0]);
    B[j+32] = (A[j+32] & masks[1]) | (A[j] & masks[0]);
  }

  // rotate 16 positions (with cyclic swaps)
  for (int j = 0; j < 16; j++) {
    uint64_t temp = B[j];
    B[j] = (B[j] & masks[3]) | (B[j+16] & masks[2]);
    B[j+16] = (B[j+16] & masks[3]) | (B[j+32] & masks[2]);
    B[j+32] = (B[j+32] & masks[3]) | (B[j+48] & masks[2]);
    B[j+48] = (B[j+48] & masks[3]) | (temp & masks[2]);
  }

  // rotate 8 positions (with cyclic swaps)
  for (int j = 0; j < 8; j++) {
    uint64_t temp = B[j];
    B[j] = (B[j] & masks[5]) | (B[j+8] & masks[4]);
    B[j+8] = (B[j+8] & masks[5]) | (B[j+16] & masks[4]);
    B[j+16] = (B[j+16] & masks[5]) | (B[j+24] & masks[4]);
    B[j+24] = (B[j+24] & masks[5]) | (B[j+32] & masks[4]);
    B[j+32] = (B[j+32] & masks[5]) | (B[j+40] & masks[4]);
    B[j+40] = (B[j+40] & masks[5]) | (B[j+48] & masks[4]);
    B[j+48] = (B[j+48] & masks[5]) | (B[j+56] & masks[4]);
    B[j+56] = (B[j+56] & masks[5]) | (temp & masks[4]);
  }

  // rotate 4 positions  
  for (int j = 0; j < 60; j++) {
    A[j] = (B[j] & masks[7]) | (B[j+4] & masks[6]);
  }
  A[60] = (B[60] & masks[7]) | (B[0] & masks[6]);
  A[61] = (B[61] & masks[7]) | (B[1] & masks[6]);
  A[62] = (B[62] & masks[7]) | (B[2] & masks[6]);
  A[63] = (B[63] & masks[7]) | (B[3] & masks[6]);

  // rotate 2 positions
  for (int j = 0; j < 62; j++) {
    B[j] = (A[j] & masks[9]) | (A[j+2] & masks[8]);
  }
  B[62] = (A[62] & masks[9]) | (A[0] & masks[8]);
  B[63] = (A[63] & masks[9]) | (A[1] & masks[8]);

  // rotate 1 position
  for (int j = 0; j < 63; j++) {
    A[j] = (B[j] & masks[11]) | (B[j+1] & masks[10]);
  }
  A[63] = (B[63] & masks[11]) | (B[0] & masks[10]);
}

// Rotates a 64x64 bit matrix
inline void rotate_submatrix(uint64_t* restrict src) {
  // row-column-row algorithm

  // rotate row r left by r+1
  for (int i = 0; i < 64; i++) { // skipping the last row makes us lose a whole tier??
    rotate_row(&src[i], i+1);
  }

  // rotate col c down by c+1
  rotate_cols(src);

  // rotate row r left by r
  for (int i = 0; i < 64; i++) { // skipping the first row makes it slower :(
    rotate_row(&src[i], i);
  }
}

inline void rotate_all_blocks(uint64_t* restrict img_64, const bits_t N, uint32_t num_blocks) {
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

__attribute__((always_inline)) void copy_block(uint64_t* restrict src, uint64_t* restrict dst, uint32_t src_stride, uint32_t dst_stride) {
  /*
  Copies from start_loc to end_loc. The offets represent the distance between rows in memory in 64 bit increments.
  For example, in an array of 64 bits they are only 1 apart, whereas in matrix they are num_blocks apart.
  */
  
  for (uint32_t i = 0; i < 64; i++) {
   *dst = reverse_endian(*src); // reverse bytes before and after rotations
   src += src_stride;
   dst += dst_stride;
 }
}

void prefetch_from_cache(uint64_t* img_64, bits_t N, uint32_t num_blocks, uint32_t start_row, uint32_t start_col, uint32_t row_height_in_blocks, uint32_t col_width_in_blocks) {
  /**
   * Prefetches the given row for the given (start row, start_col) and the 3 other corresponding blocks.
   * 
   */

  // keep track of top left corner
  uint32_t end_row = start_row + row_height_in_blocks, end_col = start_col + col_width_in_blocks;
  uint32_t next_start_row = start_col;
  uint32_t next_start_col = N/64 - end_row;
  uint32_t next_end_row = end_col;
  uint32_t next_end_col = N/64 - start_row;

  // appropriate cache lines from each quadrant
  for (uint32_t quadrant = 0; quadrant < 4; ++quadrant) {
    uint64_t* fetch_loc = img_64 + (N * start_row) + start_col;
    
    for (uint32_t lines_fetched = 0; lines_fetched < row_height_in_blocks; ++lines_fetched) {
      __builtin_prefetch(fetch_loc, 0, 3);
      fetch_loc += N; // fetch loc is 8 bytes and cache lines hold 64 bytes --> fetch 8 blocks at a time

    }

    // update to next part of quadrant
    start_col = next_start_col;
    start_row = next_start_row;
    end_col = next_end_col;
    end_row = next_end_row;

    next_start_row = start_col;
    next_start_col = N/64 - end_row;
    next_end_row = end_col;
    next_end_col = N/64 - start_row;

  }

}


