# stack-smash-lab

Controlled x86-64 stack frame and exploit-mitigation observation lab.

## Architecture

Builds unprotected, stack-canary (-fstack-protector-all), PIE/ASLR, and snprintf + AddressSanitizer variants of a stack-buffer test binary alongside x86-64 stack frame diagrams and GDB inspection notes.

## Usage & Verification

```bash
./build.sh
pytest -q tests/test_lab.py
```
