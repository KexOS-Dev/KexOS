#!/bin/bash

DIR="${1:-.}"

find "$DIR" \( \
    -name "*.c" -o \
    -name "*.h" -o \
    -name "Makefile" -o \
    -name "*.txt" -o \
    -name "*.S" -o \
    -name "*.asm" -o \
    -name "*.md" -o \
    -name "*.sh" \
\) -type f | sort | while read -r file; do
    echo "=================================================="
    echo "FILE: $file"
    echo "=================================================="
    cat "$file"
    echo
    echo
done
