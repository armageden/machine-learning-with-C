#include "nn.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define NN_IMPLIMENTATION
int main(void) {
  srand(time(0));
  Mat a = mat_alloc(2, 2);//allocated memory for 2x2 matrix
  mat_fill(a, 1);//fill the matrix with 1

  Mat b = mat_alloc(2, 2);
  mat_fill(b, 1);

  mat_print(a);
  printf("----------------------\n");
  mat_sum(a, b);
  mat_print(a);


  return 0;
}
