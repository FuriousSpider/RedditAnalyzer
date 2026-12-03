#include "redditanalyzer/cli/args.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_default_limit(void)
{
    char *argv[] = {
        "redditanalyzer",
        "-s",
        "programming"
    };

    CliArgs args;

    RaError error = cli_args_parse(3, argv, &args);

    assert(error == RA_OK);
    assert(strcmp(args.subreddit, "programming") == 0);
    assert(args.limit == 10U);
    assert(args.show_help == 0);
}

static void test_custom_limit(void)
{
    char *argv[] = {
        "redditanalyzer",
        "--subreddit",
        "programming",
        "--limit",
        "50"
    };

    CliArgs args;

    RaError error = cli_args_parse(5, argv, &args);

    assert(error == RA_OK);
    assert(args.limit == 50U);
}

static void test_short_options(void)
{
    char *argv[] = {
        "redditanalyzer",
        "-s",
        "programming",
        "-l",
        "25"
    };

    CliArgs args;

    RaError error = cli_args_parse(5, argv, &args);

    assert(error == RA_OK);
    assert(strcmp(args.subreddit, "programming") == 0);
    assert(args.limit == 25U);
}

static void test_help(void)
{
    char *argv[] = {
        "redditanalyzer",
        "--help"
    };

    CliArgs args;

    RaError error = cli_args_parse(2, argv, &args);

    assert(error == RA_OK);
    assert(args.show_help == 1);
}

static void test_invalid_limit(void)
{
    char *argv[] = {
        "redditanalyzer",
        "-s",
        "programming",
        "-l",
        "abc"
    };

    CliArgs args;

    RaError error = cli_args_parse(5, argv, &args);

    assert(error == RA_ERR_INVALID_ARGUMENT);
}

static void test_missing_subreddit(void)
{
    char *argv[] = {
        "redditanalyzer",
        "--limit",
        "10"
    };

    CliArgs args;

    RaError error = cli_args_parse(3, argv, &args);

    assert(error == RA_ERR_INVALID_ARGUMENT);
}

int main(void)
{
    test_default_limit();
    test_custom_limit();
    test_short_options();
    test_help();
    test_invalid_limit();
    test_missing_subreddit();

    return 0;
}