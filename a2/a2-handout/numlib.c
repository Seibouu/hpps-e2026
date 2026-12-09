#include "numlib.h"
#include <stdint.h>
#include <stdio.h>
#include <ctype.h>  
#include <string.h>
#include <assert.h>

void skipspaces(FILE *f) {
  while (1) {
    int c = fgetc(f);
    if (!isspace(c)) {
      if (c != EOF) {
        ungetc(c, f);
      }
      return;
    }
  }
}

int read_uint_ascii(FILE *f, uint32_t *out) {
  int read = 0;
  uint32_t num = 0;
  while (1) {
    int c = fgetc(f);
    if (c >= '0' && c <= '9') {
      num = num * 10 + (c - '0');
    } else {
      if (c != EOF) {
        ungetc(c, f);
      }
      if (read == 0) {
        if (c == EOF) {
          return EOF;
        } else {
          return 1;
        }
      } else {
        *out = num;
        return 0;
      }
    }
    read++;
  }
}

int read_double_ascii(FILE *f, double *out) {
    skipspaces(f);
    int c = fgetc(f);
    if (c == EOF) {
        return EOF;
    }
    int sign = 1;
    if (c == '-') {
        sign = -1;
    } else {
        ungetc(c, f);
    }
    uint32_t integer_part;
    if (read_uint_ascii(f, &integer_part) != 0) {
        return 1;
    }
    c = fgetc(f);
    if (c != '.') {
        return 1;
    }
    double num = integer_part;
    double div = 10.0;
    int digits = 0;
    while ((c = fgetc(f)) >= '0' && c <= '9') {
        num += (c - '0') / div;
        div *= 10;
        digits++;
    }
    if (digits == 0 || ferror(f)) {
        return 1;
    }
    if (c != EOF && !isspace(c)) {
        return 1;
    }
    *out = sign * num;
    return 0;
}

int read_uint_le(FILE *f, uint32_t *out) {
  int b0, b1, b2, b3;
  b0 = fgetc(f);

  if (b0 == EOF) {
    return EOF;
  }

  b1 = fgetc(f);
  b2 = fgetc(f);
  b3 = fgetc(f);

  if (b1 == EOF || b2 == EOF || b3 == EOF) {
    return 1;
  }

  *out =
    ((uint32_t)b0)
    | ((uint32_t)b1 << 8)
    | ((uint32_t)b2 << 16)
    | ((uint32_t)b3 << 24);
  return 0;
}

int read_uint_be(FILE *f, uint32_t *out) {
  int b0, b1, b2, b3;
  b0 = fgetc(f);

  if (b0 == EOF) {
    return EOF;
  }

  b1 = fgetc(f);
  b2 = fgetc(f);
  b3 = fgetc(f);

  if (b1 == EOF || b2 == EOF || b3 == EOF) {
    return 1;
  }

  *out =
    ((uint32_t)b3)
    | ((uint32_t)b2 << 8)
    | ((uint32_t)b1 << 16)
    | ((uint32_t)b0 << 24);
  return 0;
}

int read_double_bin(FILE *f, double *out) {
    int n = fread(out, 1, sizeof(double), f);
    if (n == 8) {
        return 0;
    } else if (n == 0 && feof(f)) {
        return EOF;
    } else {
        return 1;
    }
}

int write_uint_ascii(FILE *f, uint32_t x) {
  if (fprintf(f, "%u", x) < 0) {
    return 1;
  } else {
    return 0;
  }
}

int write_double_ascii(FILE *f, double x) {
  if (fprintf(f,"%f",x) < 0){
  return 1;
  }else{
    return 0; 
  }
   
}

int write_uint_le(FILE *f, uint32_t x) {
  fputc(x>>0,  f);
  fputc(x>>8,  f);
  fputc(x>>16, f);
  fputc(x>>24, f);
  return 0;
}

int write_uint_be(FILE *f, uint32_t x) {
  fputc(x>>24,  f);
  fputc(x>>16,  f);
  fputc(x>>8, f);
  fputc(x>>0, f);
  return 0;
}

int write_double_bin(FILE *f, double x) {
  fwrite(&x,sizeof(double), 1, f);
  return 0; 
}
