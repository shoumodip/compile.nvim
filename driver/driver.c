#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#if defined(_WIN32) || defined(_WIN64)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

static double now(void) {
#ifdef WIN32_LEAN_AND_MEAN
    LARGE_INTEGER frequency, counter;
    if (!QueryPerformanceFrequency(&frequency)) {
        return 0.0;
    }

    if (!QueryPerformanceCounter(&counter)) {
        return 0.0;
    }
    return (double) counter.QuadPart / frequency.QuadPart;
#else
    struct timespec clock;
    if (clock_gettime(CLOCK_MONOTONIC, &clock) < 0) {
        return 0.0;
    }
    return clock.tv_sec + clock.tv_nsec * 1e-9;
#endif // WIN32_LEAN_AND_MEAN
}

int main(int argc, const char **argv) {
    assert(argc == 2);
    const char *cmd = argv[1];

    fprintf(stderr, "Executing `\x1b[36m%s\x1b[0m`\n\n", cmd);
    double start = now();
    int    code = system(cmd);
    double duration = now() - start;

#ifndef WIN32_LEAN_AND_MEAN
    if (WIFSIGNALED(code)) {
        code = 128 + WTERMSIG(code);
    } else {
        code = WEXITSTATUS(code);
    }
#endif // WIN32_LEAN_AND_MEAN

    fprintf(stderr, "\nCompilation ");
    if (code == -1) {
        fprintf(stderr, "\x1b[31mexited abnormally\x1b[0m");
    } else if (code) {
        fprintf(stderr, "\x1b[31mexited abnormally\x1b[0m with code \x1b[31m%d\x1b[0m", code);
    } else {
        fprintf(stderr, "\x1b[32mfinished\x1b[0m");
    }
    fprintf(stderr, " in");

    size_t hours = floor(duration / 3600);
    size_t minutes = floor(fmod(duration, 3600) / 60);
    double seconds = fmod(duration, 60);

    if (hours > 0) {
        fprintf(stderr, " %zuh", hours);
    }

    if (minutes > 0 || (hours > 0 && seconds > 0)) {
        fprintf(stderr, " %zum", minutes);
    }

    if (seconds > 0) {
        fprintf(stderr, " %.2fs", seconds);
    }

    fprintf(stderr, "\n");
    return code;
}
