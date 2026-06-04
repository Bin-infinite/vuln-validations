#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
exec ./build/w3fdif_config_harness
