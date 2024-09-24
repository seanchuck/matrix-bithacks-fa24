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
#include "./my_utils.h"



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
#include "./my_utils.h"
#define BLOCKS_IN_CHUNK 8   // translate in chunks of 64x64 (8 byte) bit blocks


// Rotates a bit array clockwise 90 degrees
// Runs follow_the_cycles translation algorithm on chunks of 64 bits.
//
// The bit array is of `N` by `N` bits where N is a multiple of 64
void rotate_bit_matrix(uint8_t *img, const bits_t N) {
  /**
   * Rotates a binary image. 
   * Performs all rotations first, then translates the blocks working in rows.
   */

  const uint32_t num_blocks = N / 64;
  uint64_t *img_64 = (uint64_t *) img;

  // First, rotate each 64x64 bit chunk of the image
  rotate_all_blocks(img_64, N, num_blocks);

  // max i and j, constrained to the upper left quadrant
  uint32_t max_i = (num_blocks + 1) / 2; 
  uint32_t max_j = num_blocks / 2;

  // TODO: reorder loops??
  // for each block, we have to write row-by row; we might as well write the entire row at once
  for (uint32_t row = 0; row < 64; row ++) {

    for (uint32_t i_0 = 0; i_0 < max_i; i_0 += BLOCKS_IN_CHUNK) { 
      for (uint32_t j_0 = 0; j_0 < max_j; j_0 += BLOCKS_IN_CHUNK) {

        // determine how many blocks in our chunk
        uint32_t i_limit = i_0 + BLOCKS_IN_CHUNK, j_limit = j_0 + BLOCKS_IN_CHUNK;
        i_limit = (i_limit <= max_i) ? i_limit : max_i;
        j_limit = (j_limit <= max_j) ? j_limit : max_j;

        // process each block within the chunk
        for (uint32_t i = i_0; i < i_limit; i++) {
          #pragma unroll(64)
          for (uint32_t j = j_0; j < j_limit; j++) {
            uint32_t x = i, y = j;
            uint32_t offset_x = num_blocks - x - 1, offset_y = num_blocks - y - 1;

            // collect each of the 4 "corresponding" blocks i, j, with a pointer to the top left corner
            // each of 4 corresponding blocks represented as pointer to top left corner
            uint64_t *save_block_0 = img_64 + x + (N * y);
            uint64_t *save_block_1 = img_64 + offset_y + (N * x);
            uint64_t *save_block_2 = img_64 + offset_x + (N * offset_y);
            uint64_t *save_block_3 = img_64 + y + (N * offset_x);

            // perform the swap; shift by row * num_blocks to account for which row we are writing
            uint64_t temp_block = *(save_block_3 + (row * num_blocks));
            *(save_block_3 + (row * num_blocks)) = *(save_block_2 + (row * num_blocks));
            *(save_block_2 + (row * num_blocks)) = *(save_block_1 + (row * num_blocks));
            *(save_block_1 + (row * num_blocks)) = *(save_block_0 + (row * num_blocks));
            *(save_block_0 + (row * num_blocks)) = temp_block;
        
          }
        }
      }
    }
  }
}
