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

// Rotates each column c of A downwards by c+1 using the row-column-row algorithm
void rotate_cols(uint64_t A[64]) {
  uint64_t B[64]; // scratch space

  // rotate the last half of the columns up 32 positions;
  // also rotate every column one extra position

  // emulate downward rotation by rotating up or down equivalent amount
  B[0] = (A[63] & masks[0]) | (A[31] & masks[1]);
  for (int j = 1; j < 33; j++) {
    B[j] = (A[j-1] & masks[0]) | (A[j+31] & masks[1]);
  }

  for (int j = 33; j < 64; j++) {
    B[j] = (A[j-1] & masks[0]) | (A[j-33] & masks[1]);
  }

  // rotate 16 positions
  for (int j = 0; j < 16; j++) {
    A[j] = (B[j] & masks[2]) | (B[j+48] & masks[3]);
  }
  for (int j = 16; j < 64; j++) {
    A[j] = (B[j] & masks[2]) | (B[j-16] & masks[3]);
  }

  // rotate 8 positions
  B[0] = (A[0] & masks[4]) | (A[56] & masks[5]);
  B[1] = (A[1] & masks[4]) | (A[57] & masks[5]);
  B[2] = (A[2] & masks[4]) | (A[58] & masks[5]);
  B[3] = (A[3] & masks[4]) | (A[59] & masks[5]);
  B[4] = (A[4] & masks[4]) | (A[60] & masks[5]);
  B[5] = (A[5] & masks[4]) | (A[61] & masks[5]);
  B[6] = (A[6] & masks[4]) | (A[62] & masks[5]);
  B[7] = (A[7] & masks[4]) | (A[63] & masks[5]);
  for (int j = 8; j < 64; j++) {
    B[j] = (A[j] & masks[4]) | (A[j-8] & masks[5]);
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
  A[0] = (B[0] & masks[10]) | (B[63] & masks[11]);
  for (int j = 1; j < 64; j++) {
    A[j] = (B[j] & masks[10]) | (B[j-1] & masks[11]);
  }
}

// Rotates a 64x64 bit matrix
void rotate_submatrix(uint64_t matrix[64]) {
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