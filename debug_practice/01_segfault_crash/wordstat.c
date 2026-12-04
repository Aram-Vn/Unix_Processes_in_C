#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 512

/* Returns a newly allocated copy of the longest word in the line. */
static char *longest_word(const char *line)
{
    const char *best = NULL;
    size_t best_len = 0;

    const char *p = line;
    while (*p)
    {
        while (*p && isspace((unsigned char)*p))
            p++;
        const char *start = p;
        while (*p && !isspace((unsigned char)*p))
            p++;
        size_t len = (size_t)(p - start);
        if (len > best_len)
        {
            best = start;
            best_len = len;
        }
    }

    if (best == NULL)
        return NULL;
    return strndup(best, best_len);
}

static void print_stats(int line_no, const char *word)
{
    printf("line %2d: longest word \"%s\" (%zu chars)\n", line_no, word, strlen(word));
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "poem.txt";
    FILE *f = fopen(path, "r");
    if (f == NULL)
    {
        perror(path);
        return 1;
    }

    char line[MAX_LINE];
    int line_no = 0;
    while (fgets(line, sizeof(line), f) != NULL)
    {
        line_no++;
        char *word = longest_word(line);
        print_stats(line_no, word);
        free(word);
    }

    fclose(f);
    return 0;
}
