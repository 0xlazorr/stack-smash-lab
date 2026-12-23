# Stack Smash Lab Notes

## 1. x86-64 Stack Frame Layout (`vuln_unprotected`)

Compiled with `-g -O0 -fno-stack-protector -z execstack -no-pie`:

```text
High Addresses
+----------------------------------+
| Caller stack frame               |
+----------------------------------+
| Return Address (saved RIP, 8 B)  |  <- [rbp + 8]
+----------------------------------+
| Saved Frame Pointer (RBP, 8 B)   |  <- [rbp]
+----------------------------------+
| Local variables / padding        |
| buf[63]                          |
| ...                              |
| buf[0]                           |  <- [rbp - 80] (exact offset inspected via GDB)
+----------------------------------+
Low Addresses ($rsp)
```

In GDB:
- `break handle_input`
- `run AAAA`
- `info frame` prints `saved rip` and `rbp`.
- `p &buf` and `x/20gx $rsp` measure the exact byte distance from `buf[0]` to `[rbp + 8]`.

## 2. Stack Canary Variant (`vuln_canary`)

Compiled with `-fstack-protector-all`:
- Function prologue loads a 64-bit random per-process value from thread-local storage (`mov rax, QWORD PTR fs:0x28`) and places it at `[rbp - 8]`, directly between `buf` and saved `RBP`.
- Function epilogue XORs `[rbp - 8]` against `fs:0x28` before `leave; ret`. Any contiguous overflow overwriting `[rbp + 8]` corrupts `[rbp - 8]` first and calls `__stack_chk_fail` (`*** stack smashing detected ***: terminated`).

## 3. NX, ASLR, and PIE (`vuln_pie`)

- **NX (No-Execute):** Marks stack pages non-executable in page tables (`PT_GNU_STACK` `rw-` instead of `rwx`), causing `SIGSEGV` if `RIP` jumps to stack bytes.
- **ASLR + PIE:** Kernel randomizes stack, heap, shared libraries, and PIE executable base addresses on every execution (`./vuln_pie --show-sp test` prints a different `buf` address each run).

## 4. Proper Root-Cause Fix (`vuln_safe_asan`)

- `strncpy(buf, input, sizeof(buf))` is a classic broken fix because it omits the trailing `'\0'` whenever `strlen(input) >= sizeof(buf)`.
- `snprintf(buf, sizeof(buf), "%s", input)` bounds-checks the write to `sizeof(buf) - 1` characters and guarantees NUL termination. Compiling with `-fsanitize=address` verifies zero out-of-bounds accesses.
