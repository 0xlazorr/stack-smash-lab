#!/usr/bin/env bash
set -euo pipefail

gcc -g -O0 -fno-stack-protector -z execstack -no-pie vuln.c -o vuln_unprotected
gcc -g -O0 -fstack-protector-all vuln.c -o vuln_canary
gcc -g -O0 -fPIE -pie vuln.c -o vuln_pie
gcc -g -O1 -DSAFE -fsanitize=address vuln.c -o vuln_safe_asan
echo "Built all variants."
