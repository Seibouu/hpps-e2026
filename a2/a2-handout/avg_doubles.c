#include "numlib.h"
#include <stdio.h>

int main(void) {
  double sum = 0.0;
  double x;
  int count = 0;

  while (1) {
    int error = read_double_bin(stdin, &x);

    if (error == EOF) {
        break;
    }
    else if (error != 0) {
        return 1;
    }

    sum += x;
    count++;
  }

  if (count == 0) {
    return 1;
  }

  double avg = sum / count;

  if (write_double_ascii(stdout, avg) != 0){
    return 1;
  }
  putchar('\n');

  return 0;
}