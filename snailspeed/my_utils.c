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

// Rotates an N-bit array A to the left by shift_amt bits
void rotate_row(uint8_t *A, const bits_t N, const uint32_t shift_amt) {
  assert(shift_amt <= N);

  const bytes_t num_bytes = N/8;

  // rotate each byte to the left by shift_amt/8

  const uint32_t byte_rotation = shift_amt/8;

  // reverse the first byte_rotation bytes
  reverse(A, byte_rotation);
  
  // reverse the remaining N/8 - byte_rotation bytes
  reverse(A + byte_rotation, num_bytes - byte_rotation);

  // reverse all bytes
  reverse(A, num_bytes);

  // rotate the remaining shift_amt%8 bits

  const uint8_t bit_rotation = shift_amt%8;
  const uint8_t offset = 8 - bit_rotation;
  uint8_t top_bits = 0;
  uint8_t new_top_bits = 0;

  for (int i = num_bytes-1; i >= 0; i--) {
    new_top_bits = A[i] >> offset;
    A[i] <<= bit_rotation;
    A[i] |= top_bits;
    top_bits = new_top_bits;
  }

  A[num_bytes-1] |= top_bits;
}

// Rotates the column of img at index col_index downwards by shift_amt bits
void rotate_col(uint8_t *img, const uint32_t col_index, const bits_t N, const uint32_t shift_amt) {
    const uint32_t mask = 1 << (N - 1);  // mask for extracting bits
    uint32_t col = 0;

    // Gather bits
    for (int j = 0; j < N; j++) {
        col = col | (((img[j] << col_index) & mask) >> j);
    }

    // Rotate bits in col col_index down by shift_amt
    col = (col >> shift_amt) | (col << (N - shift_amt));

    // Put the rotated column bits
    for (int j = 0; j < N; j++) {
        img[j] = (img[j] & ~(mask >> col_index)) | (((col << j) >> col_index) & (mask >> col_index));
    }
}
