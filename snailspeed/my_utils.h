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

#ifndef MY_UTILS_H
#define MY_UTILS_H

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef size_t bits_t;
typedef size_t bytes_t;

// Your utility functions go here

uint64_t reverse_endian(uint64_t A);
void rotate_row(uint64_t* restrict A, const uint32_t shift_amt);
void rotate_cols(uint64_t* restrict A);
void rotate_submatrix(uint64_t* restrict src);
void rotate_all_blocks(uint64_t* restrict img_64, const bits_t N, uint32_t num_blocks);
void copy_block(uint64_t* restrict src, uint64_t* restrict dst, uint32_t src_stride, uint32_t dst_stride);
void prefetch_from_cache(uint64_t* img_64, bits_t N, uint32_t num_blocks, uint32_t start_row, uint32_t start_col, uint32_t row_width, uint32_t col_height);


#endif  // MY_UTILS_H
