#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build-host
cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -g core/hid.c core/router.c tests/test_core.c -o build-host/test_core
./build-host/test_core
