#ifndef STREAM_H
#define STREAM_H

#include <stdlib.h>
#include "myvec.h"

typedef struct {
    myvec_t<char> buff;
    int err_num;
    size_t curr;
} stream_t;

stream_t* stream_new();
void      stream_delete(stream_t* str);

#endif // STREAM_H
