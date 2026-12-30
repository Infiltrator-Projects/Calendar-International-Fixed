// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include <infiltratr/temporal_calendar.h>

namespace calendar {
using Day = int64_t;
using Date = InfiltratrTemporalCalendarFields;
using Part = InfiltratrTemporalCalendarDatePart;
constexpr Part dayPart = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY;
constexpr Part monthPart = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_MONTH;
constexpr Part yearPart = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_YEAR;
constexpr Part fullPart = INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL;
inline constexpr char id[] = "international-fixed";
inline constexpr char name[] = "International Fixed Calendar";

// Chronological quotients round down, even before the epoch. All divisors
// used by this calendar are strictly positive.
constexpr Day quotient(Day n, Day d) { return n / d - (n % d < 0); }
constexpr int wrap(Day n, int d) {
    const int r = static_cast<int>(n % d);
    return r < 0 ? r + d : r;
}
constexpr int lesser(int a, int b) { return a < b ? a : b; }
constexpr void shift(Day& y, int& m, int count, Day months) {
    const Day index = months + m - 1;
    y += quotient(index,count);
    m = wrap(index,count) + 1;
}

// Keep both the result and its length private until all writes can succeed.
class Text {
    char bytes[INFILTRATR_TEMPORAL_CALENDAR_TEXT_CAPACITY];
    size_t n = 0;
public:
    void put(char c) {
        if (n < sizeof bytes) bytes[n++] = c;
    }
    void write(const char* s) {
        while (*s && n < sizeof bytes) bytes[n++] = *s++;
    }
    void number(Day v, int width = 1) {
        uint64_t u = static_cast<uint64_t>(v);
        if (v < 0) { put('-'); --width; u = uint64_t(0) - u; }
        char digits[20];
        int used = 0;
        do {
            digits[used++] = static_cast<char>('0' + u % 10);
            u /= 10;
        } while (u);
        while (width-- > used) put('0');
        while (used) put(digits[--used]);
    }
    bool commit(char* out, size_t cap, size_t* length) const {
        if (n == 0 || n >= cap || n >= sizeof bytes) return false;
        for (size_t k = 0; k < n; ++k) out[k] = bytes[k];
        out[n] = 0;
        if (length) *length = n;
        return true;
    }
};
} // namespace calendar
