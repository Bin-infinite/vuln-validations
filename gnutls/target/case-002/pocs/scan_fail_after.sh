#!/usr/bin/env bash
set -u

bin="${1:-/home/kery-qi/yf/gnutls/row-validation-output/case-002/build/pkcs7_siginfo_fail_harness}"
start="${START:-1}"
end="${END:-300}"

for i in $(seq "$start" "$end"); do
  echo "=== FAIL_AFTER=$i ==="
  FAIL_AFTER="$i" "$bin"
  rc=$?
  echo "=== rc=$rc ==="
done
