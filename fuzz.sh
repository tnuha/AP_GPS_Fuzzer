#!/bin/env bash

OUTDIR="${OUTDIR:-out}"

afl-fuzz -i in -o $OUTDIR -- ./harness @@

