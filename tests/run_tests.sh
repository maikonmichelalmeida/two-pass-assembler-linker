#!/usr/bin/env bash
set -euo pipefail

make clean all
./build/assembler-linker examples/module1.asm examples/module2.asm build/code.txt >/dev/null
diff -u tests/expected_code.txt build/code.txt
printf '5\n' | ./build/simulator build/code.txt > build/simulator.log
grep -q 'possui valor:  120' build/simulator.log
grep -q 'Entrada encerrada' build/simulator.log

echo "two-pass assembler/linker and simulator: PASS"
