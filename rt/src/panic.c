#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <panic.h>

static FILE* _elo_internal_open_stderr() {
    #ifdef _WIN32
    return _fdopen(2, "w");
    #else
    return fdopen(2, "w");
    #endif
}

void __elo_panic(Pos pos, const char *fmt, ...) {
    FILE* file = _elo_internal_open_stderr();

    va_list args;
    fprintf(file, "%s:%zu:%zu: PANIC: ", pos.filename, pos.line, pos.col);
    va_start(args, fmt);
    vfprintf(file, fmt, args);
    va_end(args);
    fprintf(file, "\n");
    exit(1);
}

