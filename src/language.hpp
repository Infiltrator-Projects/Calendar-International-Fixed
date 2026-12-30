// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "core.hpp"
extern "C" [[gnu::weak, gnu::visibility("default")]] char* getenv(const char*) noexcept;

namespace calendar {
// Resolve LANGUAGE in priority order. Accept region, codeset and modifier
// suffixes, without treating the first two bytes of an arbitrary word as a tag.
constexpr unsigned code(char a, char b) {
    return (static_cast<unsigned char>(a)|32u)*256+(static_cast<unsigned char>(b)|32u);
}
template<typename Lookup>
inline int language(Lookup lookup, int fallback=0) {
    if (!getenv) return fallback;
    const char* s=getenv("LANGUAGE");
    if (!s || !*s) s=getenv("LC_ALL");
    if (!s || !*s) s=getenv("LC_MESSAGES");
    if (!s || !*s) s=getenv("LANG");
    while (s && *s) {
        if (s[0] && s[1] && s[1]!=':') {
            const char end=s[2];
            if (!end || end=='_' || end=='-' || end=='.' || end=='@' || end==':') {
                const int value=lookup(code(s[0],s[1]));
                if (value>=0) return value;
            }
        }
        while (*s && *s!=':') ++s;
        if (*s) ++s;
    }
    return fallback;
}
} // namespace calendar
