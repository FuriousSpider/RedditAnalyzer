#ifndef REDDITANALYZER_CLI_ARGS_H
#define REDDITANALYZER_CLI_ARGS_H

#include <stddef.h>
#include "redditanalyzer/utils/error.h"

typedef struct
{
    const char* subreddit;
    size_t limit;
    int show_help;
} CliArgs;

RaError cli_args_parse(int argc, char *argv[], CliArgs *args);
void cli_args_print_help(const char *program_name);


#endif /* REDDITANALYZER_CLI_ARGS_H */
