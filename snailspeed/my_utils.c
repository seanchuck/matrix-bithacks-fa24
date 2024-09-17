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

// Reverses the bytes in a 64-bit integer; A is a pointer to that integer
void reverse(uint64_t *A) {
    uint8_t* pointer1 = (uint8_t*) A;
    uint8_t* pointer2 = (uint8_t*) A + 7;

    while (pointer1 < pointer2) {
        // swap elements
        uint8_t byte1 = *pointer1;
        uint8_t byte2 = *pointer2;
        *pointer1 = byte2;
        *pointer2 = byte1;

        // update pointers
        pointer1++;
        pointer2--;
    }
}

// Rotates a 64-bit integer to the left by shift_amt bits; A is a pointer to that integer
void rotate_row(uint64_t *A, const uint32_t shift_amt) {
  assert(shift_amt < 64);

  *A = (*A << shift_amt) | (*A >> (64 - shift_amt));
}

void rotate_cols(uint64_t * submatrix, const uint32_t num_blocks) {
  // uint64_t B[64]; // scratch space

  // // rotate the last half of the columns up 32 positions
  // uint64_t stay_mask = 0xFFFFFFFF00000000;
  // for (int j = 0; j < 64; j++) {
  //   B[j] = (A[j] & stay_mask) | (A[(j+32)%64] & ~stay_mask);
  // }

  // // rotate 16 positions
  // stay_mask = 0xFFFF0000FFFF0000;
  // for (int j = 0; j < 64; j++) {
  //   B[j] = (A[j] & stay_mask) | (A[(j+16)%64] & ~stay_mask);
  // }

  // // rotate 8 positions
  // stay_mask = 0xFF00FF00FF00FF00;
  // for (int j = 0; j < 64; j++) {
  //   uint64_t current_row = get_row(submatrix, num_blocks, j);
  //   uint64_t next_row = get_row(submatrix, num_blocks, (j+8)%64);
  //   B[j] = (current_row & stay_mask) | (next_row & ~stay_mask);
  // }

  // // rotate 4 positions
  // stay_mask = 0xF0F0F0F0F0F0F0F0;
  // for (int j = 0; j < 64; j++) {
  //   uint64_t new_row = (B[j] & stay_mask) | (B[(j+4) % 64] & ~stay_mask);
  //   set_row(submatrix, num_blocks, j, new_row);
  // }

  // // rotate 2 positions
  // stay_mask = 0b1100110011001100110011001100110011001100110011001100110011001100;
  // for (int j = 0; j < 64; j++) {
  //   uint64_t current_row = get_row(submatrix, num_blocks, j);
  //   uint64_t next_row = get_row(submatrix, num_blocks, (j+2)%64);
  //   B[j] = (current_row & stay_mask) | (next_row & ~stay_mask);
  // }

  // // rotate 1 position
  // stay_mask = 0b1010101010101010101010101010101010101010101010101010101010101010;
  // for (int j = 0; j < 64; j++) {
  //   uint64_t new_row = (B[j] & stay_mask) | (B[(j+1) % 64] & ~stay_mask);
  //   set_row(submatrix, num_blocks, j, new_row);
  // }

  // // rotate everything 1 more position
  // uint64_t bottom_row = get_row(submatrix, num_blocks, 63);
  // for (int j = 0; j < 63; j++) {
  //   uint64_t current_row = get_row(submatrix, num_blocks, j);
  //   set_row(submatrix, num_blocks, j+1, current_row);
  // }
  // *submatrix = bottom_row;

  // reverse bytes in each row
  // row = submatrix;
  // for (int i = 0; i < 64; i++) {
  //   reverse((uint8_t*) row, 8);
  //   row += num_blocks;
  // }

  // print_bit_matrix((uint8_t*) B, 64, -1);
}

// Rotates a column downwards of a 64x64 bit matrix; col_index is indexed from the right
void rotate_col(uint64_t matrix[64], const uint32_t col_index, const uint32_t shift_amt) {
  uint64_t mask = 1ULL << col_index;
  uint64_t col = 0;

  // gather bits in column col_index
  for (int i = 0; i < 64; i++) {
    col |= ((matrix[i] & mask) >> col_index) << i;
  }

  // rotate col left by shift_amt
  col = (col << shift_amt) | (col >> (64-shift_amt));

  // put column back
  for (int i = 0; i < 64; i++) {
    matrix[i] &= ~mask; // clear ith bit
    matrix[i] |= (1ULL & (col >> i)) << col_index;
  }
}

// Rotates a 64x64 bit matrix
void rotate_submatrix(uint64_t matrix[64]) {
  // reverse bytes in each row
  for (int i = 0; i < 64; i++) { 
    reverse(&matrix[i]);
  }

  // row-column-row algorithm

  // rotate row r left by r+1
  for (int i = 0; i < 63; i++) { // skip last row
    rotate_row(&matrix[i], i+1);
  }

  // rotate col c down by c+1
  for (int i = 1; i < 64; i++) { // skip last col
    rotate_col(matrix, i, 64-i);
  }

  // rotate_cols(submatrix, num_blocks);

  // rotate row r left by r
  for (int i = 0; i < 64; i++) {
    rotate_row(&matrix[i], i);
  }

  // reverse bytes in each row
  for (int i = 0; i < 64; i++) { 
    reverse(&matrix[i]);
  }
}