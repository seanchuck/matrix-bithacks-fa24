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

// TODO: Write get_chunk and set_chunk helpers?

// Runs follow_the_cycles translation algorithm on chunks of 64 bits.
//
void follow_the_cycles_64(uint8_t *img, const bits_t N) {
  const uint32_t num_blocks = N / 64;
  uint64_t *img_64 = (uint64_t *)img;

  // TODO: extract the blocks, rotate the blocks, put the blocks back
  for (uint32_t i = 0; i < (num_blocks + 1) / 2; i++) { // + 1 for odd-size matrices
      for (uint32_t j = 0; j < (num_blocks / 2); j++) {
          uint32_t x = i, y = j;
          
          // 1. EXTRACT THE BLOCKS
          uint32_t next_x = x, next_y = y, temp;
          uint64_t *block; // starting block

          uint64_t save_block_0[64], save_block_1[64], save_block_2[64], save_block_3[64];
          uint64_t *save_blocks[4] = {save_block_0, save_block_1, save_block_2, save_block_3};
          uint64_t *save_block;
          
          // extract the blocks
          for (int quadrant = 0; quadrant < 4; quadrant++) {
              save_block = save_blocks[quadrant];
              block = img_64 + x + (N * y);

              // first iteration: populate save_block
              for (int i = 0; i < 64; i++) {
                save_block[i] = *block; // store contents of next block into save block
                block += num_blocks;
              }

              // 2. rotate the saved blocks
              rotate_submatrix(save_block);

              temp = x;
              x = num_blocks - y - 1;
              y = temp;

          }

        // 3. reinsert the blocks
        for (int quadrant = 0; quadrant < 4; quadrant++) {
            save_block = save_blocks[quadrant];

            next_x = num_blocks - y - 1, next_y = x;
            uint64_t *insert_block = img_64 + next_x + (N * next_y);

            for (int i = 0; i < 64; i++) {
              uint64_t saved_value = save_block[i];
              save_block[i] = *insert_block; // store contents of next block into save block

              *insert_block = saved_value;
              insert_block += num_blocks;
            }

            x = next_x;
            y = next_y;

        }
      }
    }

    // 4. explicitly rotate center for odd-sized matrix
    if (num_blocks & 1) {
      uint64_t save_block[64];
      uint64_t *block = img_64 + (num_blocks / 2) + (N * (num_blocks / 2)); //  center block
      
      for (int i = 0; i < 64; i++) {
        save_block[i] = *block;
        block += num_blocks;
      }
      block = img_64 + (num_blocks / 2) + (N * (num_blocks / 2));

      rotate_submatrix(save_block);

      for (int i = 0; i < 64; i++) {
        *block = save_block[i];
        block += num_blocks;
      }

  }

}

// Rotates a bit array clockwise 90 degrees
//
// The bit array is of `N` by `N` bits where N is a multiple of 64
void rotate_bit_matrix(uint8_t *img, const bits_t N)
{
  // represent img in 64-bit blocks; before it was described as an array of 8-bit blocks
  uint64_t *img_64 = (uint64_t *)img;

  // get the number of 64-bit blocks per row
  const uint32_t num_blocks = N / 64;

  // Translate each submatrix to the next quadrant
  follow_the_cycles_64(img, N);

  return;
}
