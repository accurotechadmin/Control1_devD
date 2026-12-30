#!/usr/bin/env bash
set -euo pipefail

# Run as your normal Ubuntu user, not root. Uses sudo for OS packages.
if [ "$(id -u)" -eq 0 ]; then
  echo "Run this script as a normal user with sudo access." >&2
  exit 1
fi
command -v sudo >/dev/null || { echo "sudo is required." >&2; exit 1; }
sudo apt-get update
sudo apt-get install -y git wget flex bison gperf python3 python3-pip python3-venv cmake ninja-build ccache libffi-dev libssl-dev dfu-util libusb-1.0-0 build-essential

install_dir="$HOME/control-tools/esp-idf-v5.5.7"
mkdir -p "$(dirname "$install_dir")"
if [ -e "$install_dir" ]; then
  if [ ! -d "$install_dir/.git" ] || [ "$(git -C "$install_dir" describe --tags --exact-match HEAD 2>/dev/null || true)" != "v5.5.7" ]; then
    echo "Existing $install_dir is not the expected v5.5.7 checkout; stopping without changing it." >&2
    exit 1
  fi
  if [ -n "$(git -C "$install_dir" status --porcelain)" ]; then
    echo "Existing checkout has local changes; stopping." >&2
    exit 1
  fi
else
  git clone --branch v5.5.7 --recursive https://github.com/espressif/esp-idf.git "$install_dir"
fi
git -C "$install_dir" submodule update --init --recursive
"$install_dir/install.sh" esp32p4
# shellcheck disable=SC1091
. "$install_dir/export.sh"
idf.py --version
printf '\nESP-IDF setup complete. For each new shell run:\n  source "%s/export.sh"\n' "$install_dir"
