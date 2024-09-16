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

// Reverses the first num_bytes bytes in an array A
void reverse(uint8_t *A, const bytes_t num_bytes) {
    uint8_t* pointer1 = A;
    uint8_t* pointer2 = A + num_bytes - 1;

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

// Rotates a 64-bit integer to the left by shift_amt bits
void rotate_row(uint64_t *A, const uint32_t shift_amt) {
  assert(shift_amt < 64);

  *A = (*A << shift_amt) | (*A >> (64 - shift_amt));
}

// Rotates a column downwards of a 64x64 bit submatrix of a matrix with num_blocks 64-bit blocks per row
// col_index is indexed from the right
void rotate_col(uint64_t *submatrix, const uint32_t col_index, const uint32_t num_blocks, const uint32_t shift_amt) {
  uint64_t mask = 1ULL << col_index;  
  uint64_t col = 0;

  // gather bits in column col_index
  uint64_t* row = submatrix;
  for (int i = 0; i < 64; i++) {
    col |= ((*row & mask) >> col_index) << i;
    row += num_blocks;
  }

  // rotate col left by shift_amt
  col = (col << shift_amt) | (col >> (64-shift_amt));

  // put column back
  row = submatrix;
  for (int i = 0; i < 64; i++) {
    *row &= ~mask; // clear ith bit
    *row |= (1ULL & (col >> i)) << col_index;
    row += num_blocks;
  }
}

// Rotates a 64x64 bit submatrix of a matrix with num_blocks 64-bit blocks per row
void rotate_submatrix(uint64_t *submatrix, uint32_t num_blocks) {
  // reverse bytes in each row
  uint64_t* row = submatrix;
  for (int i = 0; i < 64; i++) { 
    reverse((uint8_t*) row, 8);
    row += num_blocks;
  }

  // row-column-row algorithm

  // rotate row r left by r+1
  row = submatrix;
  for (int i = 0; i < 63; i++) { // skip last row
    rotate_row(row, i+1);
    row += num_blocks;
  }

  // rotate col c down by c+1
  for (int i = 1; i < 64; i++) { // skip last col
    rotate_col(submatrix, i, num_blocks, 64-i);
  }

  // rotate row r left by r
  row = submatrix;
  for (int i = 0; i < 64; i++) {
    rotate_row(row, i);
    row += num_blocks;
  }

  // reverse bytes in each row
  row = submatrix;
  for (int i = 0; i < 64; i++) {
    reverse((uint8_t*) row, 8);
    row += num_blocks;
  }
}