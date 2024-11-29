#include <ctype.h>
#include <string.h>
#include "communications.h"

answer_t ynp_ask(const char* question)
{
    while (true)
    {
        printf("%s?[Y/N/P] ", question);
        int ans = getc(stdin);
        if (clear_buffer(stdin) > 1)
        {
            printf("Invalid input, try again\n");
            continue;
        }

        switch (tolower(ans))
        {
        case 'y':
            return YES;

        case 'n':
            return NO;

        case 'p':
            return PASS;

        default:
            printf("Invalid input, try again\n");
            continue;
        }
    }
}
answer_t yn_ask(const char* question)
{
    while (true)
    {
        printf("%s?[Y/N] ", question);
        int ans = getc(stdin);
        if (clear_buffer(stdin) > 1)
        {
            printf("Invalid input, try again\n");
            continue;
        }

        switch (tolower(ans))
        {
        case 'y':
            return YES;

        case 'n':
            return NO;

        default:
            printf("Invalid input, try again\n");
            continue;
        }
    }
}

int clear_buffer(FILE* stream)
{
    int num = 0;
    int c = 0;
    while ((c = getc(stream)) != '\n' && c != EOF)
    {
        num++;
    }
    return num;
}

int skip_whitespace(FILE* stream)
{
    int num = 0;
    while (isspace(getc(stream)))
    {
        num++;
    }
    return num;
}

size_t fgets_no_lf (char* buff, size_t maxlen, FILE* src)
{
    char* ret = fgets(buff, (int)maxlen, src);
    if (!ret)
    {
        return 0;
    }

    size_t len = strnlen(buff, maxlen);
    if (len > 0 && buff[len - 1] == '\n')
    {
        buff[len - 1] = '\0';
        return len - 1;
    }
    return 0;
}
