#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROTL64(x, k) (((x) << (k)) | ((x) >> (64 - (k))))

#define SIMPLE_RANDOM_NEXT(state, out) do { \
    uint64_t _t; \
    (out) = ROTL64((state)[1] * 5ULL, 7) * 9ULL; \
    _t = (state)[1] << 17; \
    (state)[2] ^= (state)[0]; \
    (state)[3] ^= (state)[1]; \
    (state)[1] ^= (state)[2]; \
    (state)[0] ^= (state)[3]; \
    (state)[2] ^= _t; \
    (state)[3] = ROTL64((state)[3], 45); \
} while (0)

int main(int argc, char **argv)
{
    const char *expr;
    const char *p;
    const char *env;
    uint64_t dice = 0;
    uint64_t sides = 0;
    int64_t modifier = 0;
    int have_digits = 0;
    int mod_sign = 0;
    uint64_t s[4];
    uint64_t seed;
    uint64_t total = 0;
    uint64_t i;
    uint64_t x;
    uint64_t bound;
    uint64_t threshold;
    uint64_t r;
    char *end = NULL;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <NdM[+K|-K]>\n", argv[0]);
        return 1;
    }

    expr = argv[1];
    p = expr;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }

    if (*p == 'd' || *p == 'D') {
        dice = 1;
    } else {
        while (*p >= '0' && *p <= '9') {
            have_digits = 1;
            dice = dice * 10 + (uint64_t)(*p - '0');
            if (dice > 1000) {
                fprintf(stderr, "error: dice count out of range\n");
                return 1;
            }
            p++;
        }
        if (!have_digits) {
            fprintf(stderr, "error: invalid dice expression\n");
            return 1;
        }
        if (*p != 'd' && *p != 'D') {
            fprintf(stderr, "error: expected 'd' in dice expression\n");
            return 1;
        }
    }

    if (*p == 'd' || *p == 'D') {
        p++;
        have_digits = 0;
        while (*p >= '0' && *p <= '9') {
            have_digits = 1;
            sides = sides * 10 + (uint64_t)(*p - '0');
            if (sides > 1000000) {
                fprintf(stderr, "error: die sides out of range\n");
                return 1;
            }
            p++;
        }
        if (!have_digits || sides == 0) {
            fprintf(stderr, "error: invalid die sides\n");
            return 1;
        }
    } else {
        fprintf(stderr, "error: invalid dice expression\n");
        return 1;
    }

    if (dice == 0) {
        fprintf(stderr, "error: dice count must be positive\n");
        return 1;
    }

    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '+' || *p == '-') {
        mod_sign = (*p == '-') ? -1 : 1;
        p++;
        have_digits = 0;
        while (*p >= '0' && *p <= '9') {
            have_digits = 1;
            modifier = modifier * 10 + (*p - '0');
            if (modifier > 1000000) {
                fprintf(stderr, "error: modifier out of range\n");
                return 1;
            }
            p++;
        }
        if (!have_digits) {
            fprintf(stderr, "error: invalid modifier\n");
            return 1;
        }
        modifier *= mod_sign;
    }
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p != '\0') {
        fprintf(stderr, "error: unexpected characters in dice expression\n");
        return 1;
    }

    env = getenv("DIEROLL_SEED");
    if (env != NULL && *env != '\0') {
        seed = (uint64_t)strtoull(env, &end, 0);
        if (end == env || *end != '\0') {
            fprintf(stderr, "error: DIEROLL_SEED is not a valid number\n");
            return 2;
        }
    } else {
        uintptr_t stack_addr = (uintptr_t)&seed;
        seed = (uint64_t)time(NULL)
             ^ ((uint64_t)clock() << 1)
             ^ (uint64_t)stack_addr;
    }

    x = seed;
    for (i = 0; i < 4; i++) {
        uint64_t z;
        x += 0x9e3779b97f4a7c15ULL;
        z = x;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        z = z ^ (z >> 31);
        s[i] = z;
    }
    if ((s[0] | s[1] | s[2] | s[3]) == 0) {
        s[0] = 1;
    }

    bound = sides;
    threshold = (uint64_t)(0 - bound) % bound;
    for (i = 0; i < dice; i++) {
        do {
            SIMPLE_RANDOM_NEXT(s, r);
        } while (r < threshold);
        total += (r % bound) + 1;
    }
    total = (uint64_t)((int64_t)total + modifier);
    printf("%llu\n", (unsigned long long)total);
    return 0;
}
