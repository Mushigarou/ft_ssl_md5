#include <stdio.h>
#include "utils.h"
#include "dispatch.h"
#include "libft.h"

int main(int ac, char **av)
{
    if (ac < 2)
        usage(NULL);
    dispatch(ac - 1, &av[1]);
    return 0;
}