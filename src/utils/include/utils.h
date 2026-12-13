#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h>

__uint32_t  rotateL(u_int32_t val, u_int8_t count);
__uint32_t  rotateR(u_int32_t val, u_int8_t count);
void        print(char *fmt, ...);
void        usage(char *arg);

#endif