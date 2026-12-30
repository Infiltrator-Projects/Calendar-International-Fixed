# SPDX-License-Identifier: GPL-3.0-or-later
SHELL := /bin/bash
.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
PROVIDER_REPOSITORY := Calendar-International-Fixed
RESOURCE_NAME := International Fixed Calendar
DEPENDENCIES :=
COMMON_REVISION := 40229eeab44333eb49039826aca43e6e70e5259b
COMMON_VERSION := 1.19.98
PROFILE ?= portable
BUILD_DIR ?= build
B := $(BUILD_DIR)
empty :=
space := $(empty) $(empty)
NAME := $(B)/$(RESOURCE_NAME).so
TARGET := $(subst $(space),\ ,$(NAME))
CXXOPTS := -std=c++20 -ffp-contract=off -Wall -Wextra -Wshadow -Wpedantic -Werror -Wformat=2 -Iinterface -Isrc -I$(B)
DEF := -fPIC -fvisibility=hidden -ffreestanding -fno-builtin -fno-rtti -fno-exceptions -fno-tree-loop-distribute-patterns -fstack-protector-strong
LINK := -shared -nostdlib -Wl,--version-script=exports.map,-z,defs,-z,relro,-z,now,-z,noexecstack,--gc-sections
ifeq ($(PROFILE),portable)
  OPT := -O2 -flto $(if $(filter x86_64,$(shell uname -m)),-march=x86-64 -mtune=generic)
else ifneq ($(filter $(PROFILE),native aggressive),)
  OPT := -O3 -flto $(if $(filter x86_64,$(shell uname -m)),-march=native -mtune=native,-mcpu=native)
else
  $(error Invalid profile $(PROFILE))
endif
PGO := $(abspath $(B))/pgo
OPTS := $(B)/.compile-options
API := $(addprefix interface/infiltratr/,temporal_calendar.h temporal.h temporal_runtime.h temporal_resource.h)
.PHONY: all clean check verify-installed sanitise benchmark common-check force deb native-deb release audit-authorities
all: $(TARGET)
force:
common-check:
	@sha256sum -c --quiet tools/headers.sha256
$(API): | common-check
	@test -s "$@"
$(OPTS): force | common-check
	@mkdir -p "$(B)"
	@printf '%s\n' '$(CXX) $(PROFILE) $(CXXOPTS) $(OPT) $(DEF) $(LINK)' > "$@.next"
	@if cmp -s "$@.next" "$@"; then rm "$@.next"; else mv "$@.next" "$@"; fi
$(B)/compile-labels: tools/catalogue.cpp $(OPTS) Makefile
	$(CXX) $(CXXOPTS) -O2 "$<" -o "$@"
$(B)/labels.hpp: $(B)/compile-labels i18n/names.txt i18n/LINGUAS $(wildcard i18n/*.po)
	"$<" > "$@.tmp" && mv "$@.tmp" "$@"
$(B)/provider.o: src/provider.cpp $(wildcard src/*.hpp) $(B)/labels.hpp $(API) $(OPTS) tests/train.cpp Makefile
ifeq ($(PROFILE),aggressive)
	rm -rf -- "$(PGO)"
	mkdir -p "$(PGO)"
	$(CXX) $(CXXOPTS) $(OPT) $(DEF) -fprofile-generate="$(PGO)" -c "$<" -o "$@"
	$(CXX) $(CXXOPTS) -O2 -c tests/train.cpp -o "$(B)/train.o"
	$(CXX) $(OPT) -fprofile-generate="$(PGO)" "$(B)/train.o" "$@" -o "$(B)/train"
	"$(B)/train"
	@test -n "$$(find "$(PGO)" -name '*.gcda' -print -quit)"
	$(CXX) $(CXXOPTS) $(OPT) $(DEF) -fprofile-use="$(PGO)" -Werror=missing-profile -fprofile-correction -c "$<" -o "$@"
else
	$(CXX) $(CXXOPTS) $(OPT) $(DEF) -c "$<" -o "$@"
endif
$(TARGET): $(B)/provider.o exports.map
	$(CXX) $(DEF) $(OPT) $(LINK) "$<" -o "$@"
$(B)/contract: tests/contract.cpp $(wildcard tests/*.hpp) $(API) $(OPTS) Makefile
	$(CXX) $(CXXOPTS) -O2 "$<" -ldl -pthread -o "$@"
check: all $(B)/contract
	bash tools/verify.sh "$(NAME)" "$(B)/contract"
audit-authorities: check
	"$(B)/contract" "$(abspath $(B))/$(RESOURCE_NAME).so" --model
verify-installed: $(B)/contract
	bash tools/verify.sh "$(TEST_MODULE)" "$(B)/contract"
benchmark: all
	@test -f "$(BASELINE)" || { echo 'Set BASELINE to the original module'; exit 2; }
	$(CXX) $(CXXOPTS) -O3 tests/benchmark.cpp -ldl -pthread -o "$(B)/benchmark"
	"$(B)/benchmark" "$(BASELINE)" "$(NAME)"
sanitise: $(OPTS) $(B)/labels.hpp $(API)
	$(CXX) $(CXXOPTS) -g -O1 -fPIC -shared -fsanitize=address,undefined -fno-sanitize-recover=all src/provider.cpp -o "$(B)/checked.so"
	$(CXX) $(CXXOPTS) -g -O1 -no-pie -fsanitize=address,undefined -fno-sanitize-recover=all tests/contract.cpp -ldl -pthread -o "$(B)/checked"
	"$(B)/checked" "$(abspath $(B))/checked.so"
deb:
	+bash packaging/installer/build.sh deb --profile portable
native-deb:
	+bash packaging/installer/build.sh deb --profile aggressive
release:
	+bash packaging/installer/build.sh release
clean:
	rm -rf build

# For a clean implementation, accept a candidate independently of the source manifests.
.PHONY: conformance
conformance: $(B)/contract
	@test -n "$(TEST_MODULE)" && test -f "$(TEST_MODULE)"
	"$<" "$(TEST_MODULE)" --model
