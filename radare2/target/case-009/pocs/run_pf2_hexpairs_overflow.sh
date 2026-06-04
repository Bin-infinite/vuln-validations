#!/bin/sh
set -eu
exec /home/kery-qi/yf/radare2/build/binr/radare2/radare2 -q -N -e scr.color=0 -c "pf2 [2147483647]X" -c q malloc://16
