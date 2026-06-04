#!/usr/bin/env bash
set -eu

REPO=/home/kery-qi/yf/gnutls
OUT=/home/kery-qi/yf/gnutls/row-validation-output/case-005

unset LD_LIBRARY_PATH
export GNUTLS_CPUID_OVERRIDE=0x4
export UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1

exec "$OUT/build/hash_fast_null_harness"
