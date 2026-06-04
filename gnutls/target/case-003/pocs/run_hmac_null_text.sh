#!/bin/sh
set -eu

CASE_OUT="/home/kery-qi/yf/gnutls/row-validation-output/case-003"
REPO="/home/kery-qi/yf/gnutls"
HARNESS="$CASE_OUT/build/hmac_null_text"

export GNUTLS_CPUID_OVERRIDE=0x1

exec "$HARNESS"
