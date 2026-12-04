#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CONFIG_PATH "config/greeter.conf"

struct config
{
    char name[64];
    int times;
};

static int load_config(struct config *cfg)
{
    FILE *f = fopen(CONFIG_PATH, "r");
    if (f == NULL)
        return -1;

    int ok = fscanf(f, "name=%63s times=%d", cfg->name, &cfg->times) == 2;
    fclose(f);
    return ok ? 0 : -1;
}

int main(void)
{
    struct config cfg;
    if (load_config(&cfg) != 0)
    {
        fprintf(stderr, "greeter: failed to initialize\n");
        return 2;
    }

    for (int i = 0; i < cfg.times; i++)
        printf("Hello, %s!\n", cfg.name);
    return 0;
}
