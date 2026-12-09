#include "util.h"
#include <math.h>
#include <stdio.h>
#include <assert.h>
// √( ∑ (x[i]-y[i])² )
double distance(int d, const double *x, const double *y) {
  double sum = 0.0;

  for (int i = 0; i < d; i++) {
    double diff = x[i] - y[i];
    sum = sum + diff * diff;
  }

  sum = sqrt(sum);
  return sum;
}

int insert_if_closer(int k, int d, const double *points, int *closest, const double *query, int candidate) {
  double cand_distance = distance (d, query, &points[candidate * d]);

  if (closest[k-1] != -1) {
    double worst_dist = distance (d, query, &points[closest[k-1]*d]);
    if (cand_distance >= worst_dist) {
      return 0;
    }
  }

  closest[k-1] = candidate;

  for (int i = k-1; i>0; i--) {
    if (closest[i-1] == -1 || cand_distance < distance(d,query, &points[closest[i-1] *d])){
      int temp = closest[i-1];
      closest[i-1] = closest[i];
      closest[i] = temp;
    } else {
      break;
    }
  }

  return 1;
}
