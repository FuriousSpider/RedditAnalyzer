#include <stdio.h>

#include "redditanalyzer/cli/args.h"
#include "redditanalyzer/utils/logger.h"

int main(int argc, char *argv[])
{
    CliArgs args;

    RaError error = cli_args_parse(argc, argv, &args);

    if (error != RA_OK)
    {
        fprintf(stderr, "Error: %s\n", ra_error_string(error));
        cli_args_print_help(argv[0]);
        return 1;
    }

    if (args.show_help)
    {
        cli_args_print_help(argv[0]);
        return 0;
    }

    ra_log_info("Starting RedditAnalyzer");

    printf("RedditAnalyzer v0.1.0\n");
    printf("Subreddit: %s\n", args.subreddit);
    printf("Post limit: %zu\n", args.limit);

    ra_log_info("RedditAnalyzer shutting down");
    
    return 0;
}
