#include "stream.h"

stream_t* stream_new()
{
    stream_t* str = new stream_t;
    str->buff.ctor();
    str->err_num = 0;
    str->curr = 0;
    return str;
}

void stream_delete(stream_t* str)
{
    str->buff.dtor();
    delete(str);
}
