#!/usr/bin/env bash
set -euo pipefail
gdb build/kernel.elf -ex 'target remote :1234' -ex 'break kernel_main' -ex 'layout asm'
