#include "elem.h"
#include <stdio.h>

char outbuf[20];
char *str(elem_t e) {
  sprintf(outbuf, "(%d, %d)", e.r, e.c);
  return outbuf;
}
