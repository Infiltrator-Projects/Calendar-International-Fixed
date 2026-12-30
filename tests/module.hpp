// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <infiltratr/temporal_calendar.h>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <iostream>
using API = InfiltratrTemporalCalendarProvider;
using Fields = InfiltratrTemporalCalendarFields;
using Part = InfiltratrTemporalCalendarDatePart;
#define CHECK(x) do { if (!(x)) { std::cerr << __FILE__ << ":" << __LINE__ << " failed " #x "\n"; std::exit(1); } } while(false)
class Module {
    void* handle;
public:
    const API* p;
    Module(const char* path, const char* id, const char* name) : handle(dlopen(path,RTLD_NOW|RTLD_LOCAL)) {
        if (!handle) { std::cerr<<dlerror()<<'\n'; std::exit(1); }
        auto get = reinterpret_cast<InfiltratrTemporalCalendarProviderEntry>(
            dlsym(handle,INFILTRATR_TEMPORAL_CALENDAR_PROVIDER_SYMBOL));
        auto meta = reinterpret_cast<InfiltratrTemporalResourceMetadataEntry>(
            dlsym(handle,INFILTRATR_TEMPORAL_RESOURCE_METADATA_SYMBOL));
        CHECK(get && meta);
        p=get();
        const auto* m=meta();
        CHECK(p && p->abi_version==1 && p->struct_size==sizeof(*p));
        CHECK(m && m->abi_version==1 && m->struct_size==sizeof(*m));
        CHECK(m->kind==INFILTRATR_TEMPORAL_RESOURCE_CALENDAR && !m->supports_seconds &&
              !m->requires_latitude && !m->requires_longitude);
        CHECK(!strcmp(id,m->id) && !strcmp(id,p->calendar_id) && !strcmp(name,m->name));
        CHECK(p->fields_from_jdn && p->period_start && p->format && p->add_periods && p->add_years);
    }
    Module(const Module&)=delete;
    ~Module(){dlclose(handle);}
};
