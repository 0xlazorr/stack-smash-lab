"""Verification tests for Stack Smash Lab files, mitigations, and safe build variant."""

from pathlib import Path


def test_stack_smash_lab_artifacts():
    root = Path(__file__).resolve().parent.parent
    vuln_c = (root / "vuln.c").read_text(encoding="utf-8")
    build_sh = (root / "build.sh").read_text(encoding="utf-8")
    notes = (root / "notes.md").read_text(encoding="utf-8")

    assert "snprintf(buf, sizeof(buf)" in vuln_c
    assert "--show-sp" in vuln_c
    assert "-fno-stack-protector -z execstack -no-pie" in build_sh
    assert "-fstack-protector-all" in build_sh
    assert "-fPIE -pie" in build_sh
    assert "-DSAFE -fsanitize=address" in build_sh
    assert "fs:0x28" in notes and "strncpy" in notes
