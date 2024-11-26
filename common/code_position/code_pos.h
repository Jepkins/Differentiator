#ifndef CODE_POS_H
#define CODE_POS_H
typedef struct {
    const char* file;
    int line;
    const char* func;
} code_position_t;
#define POS__ {__FILE__, __LINE__, __func__}
#endif // CODE_POS_H
