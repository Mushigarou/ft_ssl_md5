#include <stdio.h>
#include "utils.c"
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

char    buff[10] = {0};

char*    readWriteFile(u_int32_t x) {
    int fd = open("./test.txt",
        O_CREAT |
        O_TRUNC |
        O_RDWR,
        0644
    );
    if (fd == -1) {
        perror("open error");
        exit(1);
    }
    write(fd, (void *)&x, sizeof(x));
    close(fd);
    return buff;
}


int main()
{
    __uint32_t x = 0x01020304;
    __uint32_t j = 0x80000001;
    __uint32_t z = 0x12345678;
    
    printf("== endianness, x = 0x%08x ==\n", x);
    printf("this CPU is little-endian : %d\n", IS_LITTLE_ENDIAN);
    printf("memory of x, bytes        : ");
    printHex((unsigned char *)&x, sizeof(x));
    printf("memory of x, bits         : ");
    printBits((unsigned char *)&x, sizeof(x));
    readWriteFile(x);
    printf("x written to test.txt     : see it with  xxd test.txt\n");
    printf("shifts, smallest first    : %02x %02x %02x %02x\n",
        x & 0xff,
        (x >> 8) & 0xff,
        (x >> 16) & 0xff,
        (x >> 24) & 0xff
    );
    printf("shifts, biggest first     : %02x %02x %02x %02x\n",
        (x >> 24) & 0xff,
        (x >> 16) & 0xff,
        (x >> 8) & 0xff,
        x & 0xff
    );

    printf("\n== rotation ==\n");
    u_int32_t rotatedJ = rotateL(j, 1);
    printf("memory of j, bits         : ");
    printBits((unsigned char *)&j, sizeof(j));
    printf("memory of rotL(j,1), bits : ");
    printBits((unsigned char *)&rotatedJ, sizeof(rotatedJ));
    printf("memory of rotL(j,1), bytes: ");
    printHex((unsigned char *)&rotatedJ, sizeof(rotatedJ));
    printf("value rotL(0x%08x, 1) : 0x%08x\n", j, rotatedJ);
    printf("value rotL(0x%08x, 8) : 0x%08x\n", z, rotateL(z, 8));
    printf("memory of z, bits         : ");
    printBits((unsigned char *)&z, sizeof(z));

    printf("\n== overflow ==\n");
    u_int32_t v = 0xffffffff + 1;
    printf("value 0xffffffff + 1      : 0x%08x\n", v);
    printf("memory of it, bits        : ");
    printBits((unsigned char *)&v, sizeof(u_int32_t));

    return 0;
}