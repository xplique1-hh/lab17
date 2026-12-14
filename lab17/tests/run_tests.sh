#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."
make test_arrays
./test_arrays
