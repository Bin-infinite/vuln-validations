#!/bin/sh
set -eu

GNUTLS_CPUID_OVERRIDE=0x4 \
UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
ASAN_OPTIONS=halt_on_error=1:abort_on_error=0:symbolize=1:detect_leaks=0 \
"/home/kery-qi/yf/gnutls/row-validation-output/case-004/build/hmac_null_poc" key-null
