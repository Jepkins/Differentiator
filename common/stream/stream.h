#ifndef STREAM_H
#define STREAM_H

#include <stdlib.h>
#include "myvec.h"

typedef struct {
    myvec_t<char> buff;
    size_t curr;
    int err_num;
} stream_t;

stream_t* stream_new();
void      stream_delete(stream_t* str);

#endif // STREAM_H
