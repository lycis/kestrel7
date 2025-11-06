#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <wchar.h>
#include <wchar.h>   // mbrtowc, mbstate_t
#include <unistd.h>  // usleep
#include "rooms.h"

bool debug_enabled = false;
double output_speed_regular;

void add_detail_to_room(Room *room, Detail detail) {
    for (int i = 0; i < MAX_DETAIL_KEYS; ++i) {
        if (room->details[i].key_count == 0) {
            room->details[i] = detail;
            return;
        }
    }
}

static void sleep_ms(int ms) { usleep(ms * 1000); }

static size_t next_codepoint_len(const char *s, size_t len, size_t pos, wchar_t *out) {
    mbstate_t st = (mbstate_t){0};
    size_t k = mbrtowc(out, s + pos, len - pos, &st);
    if (k == (size_t)-1 || k == (size_t)-2) return 0; // invalid/incomplete
    if (k == 0) { *out = L'\0'; return 1; }           // NUL consumes 1
    return k;                                         // bytes consumed
}

static bool is_ascii_punct_byte(char b) {
    return strchr(".,;:!?…", (unsigned char)b) != NULL;
}

static bool is_space_byte(char b) {
    return b == ' ' || b == '\t';
}

void debug_print(const char *fmt, ...) {
    if (!debug_enabled) return;
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}

void typewriter(const char *u8) {
    double cps = output_speed_regular;                // code points per second
    if (cps <= 0) cps = 40.0;
    int base_ms = (int)(1000.0 / cps);

    setvbuf(stdout, NULL, _IONBF, 0);        // snappy output

    size_t len = strlen(u8);
    for (size_t pos = 0; pos < len; ) {
        wchar_t wc;
        size_t clen = next_codepoint_len(u8, len, pos, &wc);
        if (!clen) break;                    // stop on decode error

        fwrite(u8 + pos, 1, clen, stdout);   // echo exact bytes

        if (u8[pos] == '\n')                               sleep_ms(base_ms * 2);
        else if (is_space_byte(u8[pos]))                   sleep_ms(base_ms / 2);
        else if (clen == 1 && is_ascii_punct_byte(u8[pos])) sleep_ms(base_ms * 3);
        else                                               sleep_ms(base_ms);

        pos += clen;
    }
}

void to_uppercase(char *str) {
    for ( ; *str; ++str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str - ('a' - 'A');
        }
    }
}

Room* current_room() {
    return map[position];
}
