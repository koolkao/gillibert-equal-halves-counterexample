#!/bin/sh
# Download the Left to Solve statement that the certificate targets: statements/gillibert-equal-halves.lean of
# open-math-agents PR #337 (by Luc Gillibert) at its head commit e99f9f1, and check its sha256.
# The file is not redistributed here; it is fetched from its source.
set -eu
cd "$(dirname "$0")"
URL=https://raw.githubusercontent.com/GuillaumeBAUD-coder/open-math-agents/e99f9f1a0acd655514b902c3f36cd7f934cab4fb/statements/gillibert-equal-halves.lean
SHA=9aed9a7df8bb9b61eeeed7e8a06a2f5d923abda0c84212822b3d08c5fb20cfd4
mkdir -p OMAStatements
curl -fsSL "$URL" -o OMAStatements/S_gillibert_equal_halves.lean
GOT=$(shasum -a 256 OMAStatements/S_gillibert_equal_halves.lean | cut -d' ' -f1)
if [ "$GOT" != "$SHA" ]; then echo "sha256 mismatch: $GOT (expected $SHA)" >&2; exit 1; fi
echo "OK: OMAStatements/S_gillibert_equal_halves.lean (sha256 $SHA)"
