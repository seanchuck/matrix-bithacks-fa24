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
#define NUM_TO_TRANSLATE 8   // translate in chunks of 64x64 (8 byte) bit blocks


// Rotates a bit array clockwise 90 degrees
// Runs follow_the_cycles translation algorithm on chunks of 64 bits.
//
// The bit array is of `N` by `N` bits where N is a multiple of 64
void rotate_bit_matrix(uint8_t *img, const bits_t N) {
  /**
   * Rotates a binary image. 
   * Performs all rotations first, then translates the blocks working in rows.
   * 
   */

  const uint32_t num_blocks = N / 64;
  uint64_t *img_64 = (uint64_t *) img;

  // rotate each 64x64 bit chunk of the image
  rotate_all_blocks(img_64, N, num_blocks);

  // // max i and j, constrained to the upper left quadrant
  // uint32_t max_i = (num_blocks + 1) / 2;  // + 1 for odd-size matrices
  // uint32_t max_j = num_blocks / 2;

  // // we will process row by row
  // for (uint32_t row  = 0; row < num_blocks; row ++) {
  //   // iterate through each starting position for a chunk
  //   for (uint32_t i_0 = 0; i_0 < max_i; i_0 += NUM_TO_TRANSLATE) { 
  //     for (uint32_t j_0 = 0; j_0 < max_j; j_0 += NUM_TO_TRANSLATE) {

  //       // find maximum number of values to process in this "block"; <= NUM_TO_TRANSLATE
  //       uint32_t i_limit = i_0 + NUM_TO_TRANSLATE;
  //       i_limit = (i_limit <= max_i) ? i_limit : max_i;

  //       uint32_t j_limit = j_0 + NUM_TO_TRANSLATE;
  //       j_limit = (j_limit <= max_j) ? j_limit : max_j;

  //       // process each individual value within the chunk
  //       for (uint32_t i = i_0; i < i_limit; i++) {
  //         for (uint32_t j = j_0; j < j_limit; j++) {
  //           uint32_t x = i, y = j;
  //           uint32_t temp;

  //           // get each of the 4 blocks and move to next location

  //           // collect each of the 4 blocks
  //           uint64_t save_block_0[64], save_block_1[64], save_block_2[64], save_block_3[64];
  //           uint64_t *save_blocks[4] = {save_block_0, save_block_1, save_block_2, save_block_3};

  //           for (int quadrant = 0; quadrant < 4; quadrant++) {
  //             save_blocks[quadrant] = img_64 + x + (N * y); // 64 bit increments
  //             temp = x;
  //             x = num_blocks - y - 1;
  //             y = temp;
  //           }

  //           // perform the swap
  //           uint64_t *temp_block = save_block_3;
  //           *(save_block_3 + (row * num_blocks)) = *(save_block_2 + (row * num_blocks));
  //           *(save_block_2 + (row * num_blocks)) = *(save_block_1 + (row * num_blocks));
  //           *(save_block_1 + (row * num_blocks)) = *(save_block_0 + (row * num_blocks));
  //           *(save_block_0 + (row * num_blocks)) = *(temp_block + (row * num_blocks));

          

  //         }
  //       }
  //     }
  //   }
  // }
}




















// // Rotates a bit array clockwise 90 degrees
// // Runs follow_the_cycles translation algorithm on chunks of 64 bits.
// //
// // The bit array is of `N` by `N` bits where N is a multiple of 64
// void rotate_bit_matrix(uint8_t *img, const bits_t N) {
//   const uint32_t num_blocks = N / 64;
//   uint64_t *img_64 = (uint64_t *)img;

//   // translate in chunks of 6x6 64x64 bit blocks
//   const uint32_t num_to_translate = 8;

//   uint32_t max_i = (num_blocks + 1) / 2;  // + 1 for odd-size matrices
//   uint32_t max_j = num_blocks / 2;

//   // iterate through each starting position for a chunk
//   for (uint32_t i0 = 0; i0 < max_i; i0 += num_to_translate) { 
//     for (uint32_t j0 = 0; j0 < max_j; j0 += num_to_translate) {

//       uint32_t i_limit = i0 + num_to_translate;
//       i_limit = (i_limit <= max_i) ? i_limit : max_i;

//       uint32_t j_limit = j0 + num_to_translate;
//       j_limit = (j_limit <= max_j) ? j_limit : max_j;

//       // iterate through each 64x64 bit block within a chunk
//       for (uint32_t i = i0; i < i_limit; i++) {
//         for (uint32_t j = j0; j < j_limit; j++) {
//           uint32_t x = i, y = j;
          
          // // 1. EXTRACT THE BLOCKS
          // uint32_t next_x = x, next_y = y, temp;
          // uint64_t *block;  // starting block

          // uint64_t save_block_0[64], save_block_1[64], save_block_2[64], save_block_3[64];
          // uint64_t *save_blocks[4] = {save_block_0, save_block_1, save_block_2, save_block_3};
          // uint64_t *save_block;
          
          // // extract the blocks
          // for (int quadrant = 0; quadrant < 4; quadrant++) {
          //   save_block = save_blocks[quadrant];
          //   block = img_64 + x + (N * y);

          //   // first iteration: populate save_block
          //   for (int i = 0; i < 64; i++) {
          //     save_block[i] = *block;  // store contents of next block into save block
          //     block += num_blocks;
          //   }

          //   // 2. rotate the saved blocks
          //   rotate_submatrix(save_block);

          //   temp = x;
          //   x = num_blocks - y - 1;
          //   y = temp;
          // }

          // // 3. reinsert the blocks
          // for (int quadrant = 0; quadrant < 4; quadrant++) {
          //   save_block = save_blocks[quadrant];

          //   next_x = num_blocks - y - 1, next_y = x;
          //   uint64_t *insert_block = img_64 + next_x + (N * next_y);

          //   for (int i = 0; i < 64; i++) {
          //     uint64_t saved_value = save_block[i];
          //     *insert_block = saved_value;
          //     insert_block += num_blocks;
          //   }

          //   x = next_x;
          //   y = next_y;
          // }
//         }
//       }
//     }
//   }

//   // 4. explicitly rotate center for odd-sized matrix
//   if (num_blocks & 1) {
//     uint64_t save_block[64];
//     uint64_t *block = img_64 + (num_blocks / 2) + (N * (num_blocks / 2));  // center block

//     for (int i = 0; i < 64; i++) {
//       save_block[i] = *block;
//       block += num_blocks;
//     }
//     block = img_64 + (num_blocks / 2) + (N * (num_blocks / 2));

//     rotate_submatrix(save_block);

//     for (int i = 0; i < 64; i++) {
//       *block = save_block[i];
//       block += num_blocks;
//     }
//   }
// }
