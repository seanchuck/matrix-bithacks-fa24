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

#include "../utils/utils.h"
#include "my_utils.h"

// Rotates a bit array clockwise 90 degrees
//
// The bit array is of `N` by `N` bits where N is a multiple of 64
void rotate_bit_matrix(uint8_t *img, const bits_t N) {
  // represent img in 64-bit blocks; before it was described as an array of 8-bit blocks
  uint64_t* img_64 = (uint64_t*) img;

  // get the number of 64-bit blocks per row
  const uint32_t num_blocks = N / 64;

  // rotate each 64 x 64 bit submatrix
  for (int i = 0; i < num_blocks; i++) {  // row: incrementing i brings to next section horizotally
    for (int j = 0; j < num_blocks; j++) { // col: incrementing by N*j brings next section vertically
      rotate_submatrix(img_64 + i + (N * j), num_blocks);
    }
  }

  // TODO: move each submatrix to the next quadrant
  // follow_the_cycles_64(img, N);

  return;
}
