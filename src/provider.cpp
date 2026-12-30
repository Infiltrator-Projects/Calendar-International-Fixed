// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#include "model.hpp"
#include "display.hpp"

namespace {
using namespace calendar;
using API = InfiltratrTemporalCalendarProvider;
using Info = InfiltratrTemporalResourceMetadata;

bool fields(const API* self, Day j, Date* out) noexcept {
    if (!self || !out || !valid(j)) return false;
    Date d{};
    if (!readDate(j,d)) return false;
    *out = d;
    return true;
}
bool format(const API* self, Day j, Part part, char* dst, size_t cap, size_t* size) noexcept {
    if (!self || !dst || cap==0 || part<dayPart || part>fullPart || !valid(j)) return false;
    Date d{};
    if (!readDate(j,d)) return false;
    Text value;
    render(value,j,d,part);
    return value.commit(dst,cap,size);
}
bool start(const API* self, Day j, Day* out) noexcept {
    if (!self || !out || !valid(j)) return false;
    Day result;
    if (!first(j,result) || !valid(result)) return false;
    *out = result;
    return true;
}
template<bool byYear>
bool navigate(const API* self, Day j, int32_t amount, Day* out) noexcept {
    if (!self || !out || !valid(j)) return false;
    Day result = j;
    if (amount && !move(j,Day(amount),byYear,result)) return false;
    if (!valid(result)) return false;
    *out = result;
    return true;
}

constexpr Info info { sizeof(Info), INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    INFILTRATR_TEMPORAL_RESOURCE_CALENDAR, id, name, false, false, false };
constexpr API provider { sizeof(API), INFILTRATR_TEMPORAL_CALENDAR_PROVIDER_ABI,
    id, fields, format, start, navigate<false>, navigate<true> };
}
extern "C" [[gnu::visibility("default")]]
const Info* infiltratr_temporal_resource_metadata_v1() noexcept { return &info; }
extern "C" [[gnu::visibility("default")]]
const API* infiltratr_temporal_calendar_provider_v1() noexcept { return &provider; }

#if defined(__SSP_STRONG__) && !__STDC_HOSTED__
extern "C" [[gnu::visibility("hidden"), gnu::used, noreturn]]
void __stack_chk_fail() noexcept { __builtin_trap(); }
#endif
