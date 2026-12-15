#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "utils.h"
#include "libft.h"

#define IS_LITTLE_ENDIAN (1 == *(unsigned char *)&(const int){1})
#define IS_BIG_ENDIAN (0 == *(unsigned char *)&(const int){1})

// MSB goes to LSB
void    btoiMsb(char *str) {
    if ((str == NULL) | (ft_strlen(str) != 32))
        return ;
    u_int32_t result = 0;
    for (int i = 0;*str != '\0'; str++, i++) {
        if (*str == '1')
            result |= (1 << i);
    }
    printf("result = %d\n", result);
}

// LSB goes to LSB
void    btoiLsb(char *str) {
    if ((str == NULL) | (ft_strlen(str) != 32))
        return ;

    u_int32_t result = 0;

    for (int i = 0, j = 31; j >= 0; i++, j--) {
        if (str[j] == '1')
            result |= (1 << i);
    }
    printf("result = %d\n", result);
}

// Prints from MSB to LSB
void    printByte(u_int8_t bytes) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", ((bytes >> i) & 1));
    }
}

// Prints from MSB to LSB
void    printBits(unsigned char* bytes, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printByte(bytes[i]);
        printf(" ");
    }
    printf("\n");
}

// Prints from MSB to LSB
void    printHex(unsigned char* bytes, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x ", bytes[i]);
    }
    printf("\n");
}

__uint32_t  rotateL(u_int32_t val, u_int8_t count) {
    return ((val << count) | (val >> (32 - count)));
}


__uint32_t  rotateR(u_int32_t val, u_int8_t count) {
    return ((val << (32 - count)) | (val >> count));
}
