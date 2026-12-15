#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <errno.h>
#include "libft.h"

// o: output -- e: error
void    print(char *fmt, ...)
{
    va_list ap;
    char *s;

    va_start(ap, fmt);
    while (*fmt)
        switch (*fmt++) {
        case 'o':
            s = va_arg(ap, char *);
            write(STDOUT_FILENO, s, ft_strlen(s));
            break;
        case 'e':
            s = va_arg(ap, char *);
            write(STDERR_FILENO, s, ft_strlen(s));
            break;
        }
    va_end(ap);
}

void    usage(char *arg) {
    if (arg == NULL)
        print("%e", "usage: ft_ssl command [flags] [file/string]\n\0");
    else {
        print("%e%e%e%e", "ft_ssl: Error: ", arg, " an invalid command.\n\n",
            "Commands:\nmd5\nsha256\n\nFlags:\n-p -q -r -s\n"
        );
    }
    exit(1);
}

