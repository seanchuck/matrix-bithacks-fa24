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


inline void reverse_endian(uint64_t *A) {
    // 32-bit swap
    *A = ((*A & 0x00000000FFFFFFFF) << 32) | ((*A & 0xFFFFFFFF00000000) >> 32);

    // 16-bit swap
    *A = ((*A & 0x0000FFFF0000FFFF) << 16) | ((*A & 0xFFFF0000FFFF0000) >> 16);

    // 8-bit swap
    *A = ((*A & 0x00FF00FF00FF00FF) << 8) | ((*A & 0xFF00FF00FF00FF00) >> 8);
}


// Rotates a 64-bit integer to the left by shift_amt bits; A is a pointer to that integer
inline void rotate_row(uint64_t *A, const uint32_t shift_amt) {
  assert(0 < shift_amt && shift_amt < 64);
  *A = (*A << shift_amt) | (*A >> (64 - shift_amt));
}

// Rotates each column c of A downwards by c+1
void rotate_cols(uint64_t A[64]) {
  uint64_t B[64]; // scratch space
  uint32_t scratch_row;

  // rotate the last half of the columns up 32 positions;
  // also rotate every column one extra position
  uint64_t stay_mask = 0xFFFFFFFF00000000;

  // emulate downward rotation by rotating up or down equivalent amount
  B[0] = (A[63] & stay_mask) | (A[31] & ~stay_mask);
  for (int j = 1; j < 33; j++) {
    B[j] = (A[j-1] & stay_mask) | (A[j+31] & ~stay_mask);
  }

  for (int j = 33; j < 64; j++) {
    B[j] = (A[j-1] & stay_mask) | (A[j-33] & ~stay_mask);
  }

  // rotate 16 positions
  stay_mask = 0xFFFF0000FFFF0000;
  for (int j = 0; j < 16; j++) {
    A[j] = (B[j] & stay_mask) | (B[j+48] & ~stay_mask);
  }
  for (int j = 16; j < 64; j++) {
    A[j] = (B[j] & stay_mask) | (B[j-16] & ~stay_mask);
  }

  // rotate 8 positions
  stay_mask = 0xFF00FF00FF00FF00;
  B[0] = (A[0] & stay_mask) | (A[56] & ~stay_mask);
  B[1] = (A[1] & stay_mask) | (A[57] & ~stay_mask);
  B[2] = (A[2] & stay_mask) | (A[58] & ~stay_mask);
  B[3] = (A[3] & stay_mask) | (A[59] & ~stay_mask);
  B[4] = (A[4] & stay_mask) | (A[60] & ~stay_mask);
  B[5] = (A[5] & stay_mask) | (A[61] & ~stay_mask);
  B[6] = (A[6] & stay_mask) | (A[62] & ~stay_mask);
  B[7] = (A[7] & stay_mask) | (A[63] & ~stay_mask);
  // for (int j = 8; j < 64; j++) {
  //   B[j] = (A[j] & stay_mask) | (A[j-8] & ~stay_mask);
  // }

  for (int j = 0; j < 8; j++) {
    for (int k = 1; k < 8; k ++) { 
      scratch_row = j + k * 8;
      B[scratch_row] = (A[scratch_row] & stay_mask) | (A[scratch_row-8] & ~stay_mask);
    }
  }

  // rotate 4 positions
  stay_mask = 0xF0F0F0F0F0F0F0F0;
  A[0] = (B[0] & stay_mask) | (B[60] & ~stay_mask);
  A[1] = (B[1] & stay_mask) | (B[61] & ~stay_mask);
  A[2] = (B[2] & stay_mask) | (B[62] & ~stay_mask);
  A[3] = (B[3] & stay_mask) | (B[63] & ~stay_mask);
  // for (int j = 4; j < 64; j++) {
  //   A[j] = (B[j] & stay_mask) | (B[j-4] & ~stay_mask);
  // }

  for (int j = 0; j < 4; j++) {
    for (int k = 1; k < 16; k ++) {
      scratch_row = j + k * 4;
      A[scratch_row] = (B[scratch_row] & stay_mask) | (B[scratch_row-4] & ~stay_mask);
    }
  }

  // rotate 2 positions
  stay_mask = 0b1100110011001100110011001100110011001100110011001100110011001100;
  B[0] = (A[0] & stay_mask) | (A[62] & ~stay_mask);
  B[1] = (A[1] & stay_mask) | (A[63] & ~stay_mask);

  for (int j = 0; j < 2; j++) {
    for (int k = 1; k < 32; k ++) { // should improve cache locality within these inner loops
      scratch_row = j + k * 2;
      A[scratch_row] = (B[scratch_row] & stay_mask) | (B[scratch_row-2] & ~stay_mask);
    }
  }

  // for (int j = 2; j < 64; j++) {
  //   B[j] = (A[j] & stay_mask) | (A[j-2] & ~stay_mask);
  // }

  // rotate 1 position
  stay_mask = 0b1010101010101010101010101010101010101010101010101010101010101010;
  A[0] = (B[0] & stay_mask) | (B[63] & ~stay_mask);
  for (int j = 1; j < 64; j++) {
    A[j] = (B[j] & stay_mask) | (B[j-1] & ~stay_mask);
  }
}

// Rotates a 64x64 bit matrix
void rotate_submatrix(uint64_t matrix[64]) {
  // row-column-row algorithm

  // reverse bytes in each row and
  // rotate row r left by r+1
  for (uint32_t i = 0; i < 63; i++) { // skip last row
    uint64_t* row = &matrix[i];
    reverse_endian(row);
    rotate_row(row, i+1);
  }
  reverse_endian(&matrix[63]);

  // rotate col c down by c+1
  rotate_cols(matrix);

  // rotate row r left by r and
  // reverse bytes in each row
  reverse_endian(&matrix[0]);
  for (uint32_t i = 1; i < 64; i++) { // skip first row
    uint64_t* row = &matrix[i];
    rotate_row(row, i);
    reverse_endian(row);
  }
}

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