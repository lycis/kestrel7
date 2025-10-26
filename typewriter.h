// typewriter.h — UTF-8 codepoint-safe typewriter (macOS/POSIX friendly)
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Print UTF-8 text with a typewriter effect at ~cps codepoints per second.
// Notes:
//  - Call setlocale(LC_ALL, "") once in main() so decoding uses your UTF-8 locale.
//  - This is codepoint-based (won't split multibyte chars), not grapheme-aware.
void typewriter_u8(const char *u8, double cps);

#ifdef __cplusplus
}
#endif
