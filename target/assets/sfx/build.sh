#!/bin/sh
# Rebuild every sound with sox. These are synthesized, not recorded.
# Run it from the lesson folder.
set -e
OUT=assets/sfx
one() {
  name=$1
  shift
  sox -R -n -r 22050 -c 1 -C 4 "$OUT/$name.ogg" synth "$@"
}
one pistol 0.16 whitenoise fade l 0 0.16 0.15 lowpass 4200 gain -n -5
one shotgun 0.42 whitenoise fade l 0 0.42 0.4 lowpass 2200 gain -n -3
one chaingun 0.1 whitenoise fade l 0 0.1 0.09 lowpass 5200 gain -n -7
one launcher 0.5 brownnoise fade l 0.01 0.5 0.4 highpass 120 gain -n -4
one empty 0.05 square 1800 fade l 0 0.05 0.04 gain -n -16
one hit 0.1 sine 240:80 fade l 0 0.1 0.09 gain -n -8
one kill 0.5 sawtooth 180:40 fade l 0 0.5 0.4 lowpass 1400 gain -n -6
one hurt 0.25 triangle 300:140 fade l 0 0.25 0.2 gain -n -5
one pickup 0.2 square 660:1320 fade l 0.005 0.2 0.15 gain -n -14
one door 0.6 triangle 70:130 fade l 0.03 0.6 0.25 gain -n -7
one denied 0.25 square 140 fade l 0 0.25 0.1 gain -n -14
one boom 0.9 brownnoise fade l 0 0.9 0.85 lowpass 900 gain -n -2
one secret 0.7 sine 440:1760 fade l 0.02 0.7 0.4 gain -n -9
one teleport 0.6 sine 1500:200 fade l 0.01 0.6 0.4 gain -n -9
one click 0.04 square 900 fade l 0 0.04 0.03 gain -n -16
one step 0.08 brownnoise fade l 0 0.08 0.07 lowpass 700 gain -n -14
