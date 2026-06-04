#!/usr/bin/env bash
set -euo pipefail

REPO="${REPO:-/home/kery-qi/yf/ffmpeg}"

cd "$REPO"
./build/ffmpeg \
  -hide_banner -v verbose \
  -f lavfi -i nullsrc=s=16x8:d=0.1 \
  -vf 'v360=input=equirect:output=flat:interp=line:w=32767:h_fov=0.000001:v_fov=180' \
  -frames:v 1 \
  -f null -
