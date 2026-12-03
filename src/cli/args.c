#include "redditanalyzer/cli/args.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_POST_LIMIT 10U

static RaError parse_limit(const char *value, size_t *limit)
{
    if (value == NULL || limit == NULL || value[0] == '\0')
    {
        return RA_ERR_INVALID_ARGUMENT;
    }

    errno = 0;

    char *end = NULL;
    unsigned long parsed = strtoul(value, &end, 10);

    if (errno != 0 || end == value || *end != '\0' || parsed == 0U || parsed > (unsigned long)((size_t)-1))
    {
        return RA_ERR_INVALID_ARGUMENT;
    }

    *limit = (size_t)parsed;

    return RA_OK;
}

void cli_args_print_help(const char *program_name)
{
    const char *name = program_name != NULL ? program_name : "redditanalyzer";

    printf("Usage: %s [OPTIONS]\n\n", name);
    printf("Options:\n");
    printf("   -h, --help               Show this help message\n");
    printf("   -s, --subreddit NAME     Subreddit to analyze\n");
    printf("   -l, --limit NUMBER       Number of posts to fetch (default: %u)\n", DEFAULT_POST_LIMIT);
}

RaError cli_args_parse(int argc, char *argv[], CliArgs *args)
{
    if (argc < 1 || argv == NULL || args == NULL)
    {
        return RA_ERR_INVALID_ARGUMENT;
    }

    args->subreddit = NULL;
    args->limit = DEFAULT_POST_LIMIT;
    args->show_help = 0;

    for (int i = 1; i < argc; ++i)
    {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0)
        {
            args->show_help = 1;
            continue;
        }

        if (strcmp(argv[i], "--subreddit") == 0 || strcmp(argv[i], "-s") == 0)
        {
            if (i + 1 >= argc || argv[i+1][0] == '-')
            {
                return RA_ERR_INVALID_ARGUMENT;
            }

            args->subreddit = argv[++i];
            continue;
        }

        if (strcmp(argv[i], "--limit") == 0 || strcmp(argv[i], "-l") == 0)
        {
            if (i + 1 >= argc)
            {
                return RA_ERR_INVALID_ARGUMENT;
            }

            RaError error = parse_limit(argv[++i], &args->limit);

            if (error != RA_OK)
            {
                return error;
            }

            continue;
        }

        return RA_ERR_INVALID_ARGUMENT;
    }

    if (!args->show_help && args->subreddit == NULL)
    {
        return RA_ERR_INVALID_ARGUMENT;
    }

    return RA_OK;
}