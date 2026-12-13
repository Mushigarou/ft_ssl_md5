#include <stdlib.h>
#include <stdio.h>

__uint32_t  rotateL(u_int32_t val, u_int8_t count) {
    return ((val << count) | (val >> (32 - count)));
}

__uint32_t  rotateR(u_int32_t val, u_int8_t count) {
    return ((val << (32 - count)) | (val >> count));
}
