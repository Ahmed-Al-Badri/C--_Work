#!/bin/bash

VAL="$(pwd)_backUp/$(date)"
mkdir -p "$VAL"
cp *.c *.h SAVE* Makefile "$VAL/." 2> /dev/null
