#include "algo.h"
#include "utils.h"
#include "libft.h"
#include <stdio.h>
#include <string.h>

#define MD5 "md5"
#define SHA_256 "sha256"

typedef int (*fn_cmd)(int ac, char** av);

typedef enum {
    TYPE_DIGEST
} Category;

typedef struct Entries {
    char*               name;
    Category            type;
    fn_cmd              fn;
} CommandEntries;

const CommandEntries    g_entries[] = {
    { MD5, TYPE_DIGEST, md5 },
    { SHA_256, TYPE_DIGEST, sha256 },
}; 

int    dispatch(int ac, char **av) {
    size_t  g_entries_len = sizeof(g_entries) / sizeof(g_entries[0]);
    for (size_t i = 0; i < g_entries_len; i++) {
        const char* algo = g_entries[i].name;
        if (ft_strncmp(algo, av[0], ft_strlen(algo)) == 0
            && ft_strlen(algo) == ft_strlen(av[0]))
            return g_entries[i].fn(ac - 1, &av[1]);
    }
    usage(av[0]);
    return 1;
}