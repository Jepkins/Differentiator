#ifndef COMMUNICATIONS_H
#define COMMUNICATIONS_H

#include <stdio.h>

enum answer_t {
    YES,
    NO,
    PASS
};
answer_t ynp_ask(const char* question);
answer_t yn_ask (const char* question);
int clear_buffer   (FILE* stream);
int skip_whitespace(FILE* stream);

size_t fgets_no_lf (char* buff, size_t maxlen, FILE* src);

#endif // COMMUNICATIONS_H
