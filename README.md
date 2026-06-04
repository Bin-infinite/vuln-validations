# Persisting Vulnerability Validations

This repository contains copied validation folders for cases selected from the non-`linux` repositories.

For repositories with a separate latest-version recheck, cases satisfy both conditions:

1. The target-version validation is confirmed and has sanitizer evidence.
2. A latest-version recheck shows the issue is still present.

Each included repository has both target-version evidence under `target/` and latest-version evidence under `latest/`.

The layout is:

- `<repo>/target/case-*`: validation folder from the target-version repository.
- `<repo>/latest/case-*`: validation folder from the latest-version recheck, when available.
- `selected-cases.tsv`: machine-readable list of included cases.

## Included Cases

| Repository | Cases | Count |
| --- | --- | ---: |
| ffmpeg | case-003, case-009, case-012, case-014, case-020, case-023, case-024, case-027, case-028, case-029, case-030 | 11 |
| gnutls | case-002, case-003, case-004, case-005 | 4 |
| gpac | case-001, case-004, case-007, case-014, case-015, case-017, case-023, case-024, case-025, case-026, case-028, case-029, case-037, case-042, case-043, case-044, case-045, case-046, case-049, case-052, case-054, case-056, case-059, case-061, case-063, case-065, case-069 | 27 |
| imagemagick | case-008, case-015, case-017, case-018, case-019, case-022, case-025, case-026, case-028, case-033, case-036, case-039, case-056, case-057 | 14 |
| openjpeg | case-004, case-005, case-006, case-008 | 4 |
| radare2 | case-002, case-007, case-008, case-009, case-010, case-012, case-015, case-018, case-027, case-028, case-029, case-031, case-032 | 13 |

Total included cases: 73.

## Source Directories

Target-version evidence was copied from:

- `ffmpeg/row-validation-output`
- `gnutls/row-validation-output`
- `gpac/row-validation-output`
- `imagemagick/row-validation-output`
- `openjpeg/row-validation-output`
- `radare2/row-validation-output`

Latest-version evidence was copied from:

- `ffmpeg-latest/latest-recheck`
- `/tmp/gpac-latest-recheck-20260604`
- `gnutls-latest-validation`
- `imagemagick-latest-verify/latest-validation-output`
- `/tmp/openjpeg-latest-results`
- `radare2/latest-validation-output`

## Excluded Repositories

- `httpd`: one target-version case is confirmed, but no separate latest-version validation folder was found.

`linux` was intentionally excluded per request.

## Excluded Cases

- `gpac/case-076`: target-version validation is confirmed, but the sanitizer latest recheck on `db3815307d1594fc34cb757d4509834a9d2e12bf` did not reproduce it.
