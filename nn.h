#ifndef NN_H_
#define NN_H_

// float d[]={0,0,0,
//  0,1,1,
//  1,0,1,
//  1,1,1
//  };

// Mat di={.rows=4, .cols=2 ,.stride=3 .es=&d[0]};
// Mat do={.rows=4, .cols=1 ,.stride=3 .es=&d[3]};
// #include <stdlib.h>
#include <stddef.h>
#include <stdio.h>

#ifndef NN_MALLOC
#include <stdlib.h>
#define NN_MALLOC malloc
#endif // NN_MALLOC

#ifndef NN_ASSERT
#include <assert.h>
#define NN_ASSERT assert
#endif // NN_ASSERT

typedef struct {//matrix structure
  size_t rows, cols;
  float *es;
} Mat;

#define MAT_AT(m, i, j) (m).es[(i) * (m).cols + (j)]//access the matrix element

float rand_float(void);

Mat mat_alloc(size_t rows, size_t cols);//allocate memory for the matrix
void mat_fill(Mat m, float val);
void mat_rand(Mat m, float low, float high);
void mat_dot(Mat dst, Mat a, Mat b);
void mat_sum(Mat dst, Mat a);
void mat_print(Mat m);
#endif // NN_H_

#ifndef NN_IMPLIMENTATION //if the implementation is not defined
float rand_float(void) { return (float)rand() / (float)RAND_MAX; }

Mat mat_alloc(size_t rows, size_t cols) {//allocate memory for the matrix
  Mat m;
  m.rows = rows;
  m.cols = cols;
  m.es = NN_MALLOC(sizeof(*m.es) * rows * cols);//allocate memory for the matrix
  NN_ASSERT(m.es != NULL);
  return m;
}
void mat_dot(Mat dst, Mat a, Mat b) {
  NN_ASSERT(a.cols == b.rows);
  size_t n = a.cols;
  NN_ASSERT(dst.rows == a.rows);
  NN_ASSERT(dst.cols == b.cols);

  for (size_t i = 0; i < dst.rows; ++i) {
    for (size_t j = 0; j < dst.cols; ++j) {
      for (size_t k = 0; k < n; ++k) {
        MAT_AT(dst, i, j) += MAT_AT(a, i, k) * MAT_AT(b, k, j);
      }
    }
  }
} 
void mat_sum(Mat dst, Mat a) {
  NN_ASSERT(dst.rows == a.rows);
  NN_ASSERT(dst.cols == a.cols);
  for (size_t i = 0; i < dst.rows; ++i) {
    for (size_t j = 0; j < dst.cols; ++j) {
      MAT_AT(dst, i, j) += MAT_AT(a, i, j);
    }
  }
}

void mat_print(Mat m) {

  for (size_t i = 0; i < m.rows; ++i) {
    for (size_t j = 0; j < m.cols; ++j) {
      printf("%f ", MAT_AT(m, i, j));
    }
    printf("\n");
  }
}
void mat_fill(Mat m, float val){//fill the matrix with a value
  for (size_t i = 0; i < m.rows; ++i) {
    for (size_t j = 0; j < m.cols; ++j) {
      MAT_AT(m, i, j) = val;
    }
  }
}
void mat_rand(Mat m, float low, float high) { // need to randomize this stuff
  for (size_t i = 0; i < m.rows; ++i) {
    for (size_t j = 0; j < m.cols; ++j) {
      MAT_AT(m, i, j) = rand_float() * (high - low) + low;
    }
  }
}

#endif // NN_IMPLIMENTATION