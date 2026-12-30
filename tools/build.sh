#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root/firmware/ble-switch"
command -v idf.py >/dev/null || { echo "Activate ESP-IDF v5.5.7 first" >&2; exit 1; }
idf.py --version | grep -F 'v5.5.7' || { echo "ESP-IDF v5.5.7 required" >&2; exit 1; }
mkdir -p build
# Lock the project build directory to prevent overlapping local/remote jobs.
exec 9>build/.control-build.lock
flock -n 9 || { echo "Build already running" >&2; exit 75; }
bash tests/run.sh
config_hash=$(sha256sum sdkconfig.defaults | cut -d ' ' -f 1)
if [[ ! -f build/defaults.sha256 || ! -f sdkconfig.switch || "$(cat build/defaults.sha256)" != "$config_hash" ]]; then
  cp sdkconfig.defaults sdkconfig.switch
  printf '%s\n' "$config_hash" > build/defaults.sha256
fi
args=(-B build -DIDF_TARGET=esp32p4 -DSDKCONFIG="$PWD/sdkconfig.switch" -DSDKCONFIG_DEFAULTS="$PWD/sdkconfig.defaults")
lock_hash=$(sha256sum dependencies.lock)
idf.py "${args[@]}" reconfigure
for setting in CONFIG_PARTITION_TABLE_CUSTOM=y CONFIG_ESP_HOSTED_MEMPOOL_PREFER_SPIRAM=y CONFIG_CACHE_L2_CACHE_LINE_64B=y CONFIG_ESP_HOSTED_SDIO_RESET_ACTIVE_HIGH=y; do
  grep -qx "$setting" sdkconfig.switch || { echo "Required setting missing: $setting" >&2; exit 1; }
done
idf.py "${args[@]}" build
[[ "$(sha256sum dependencies.lock)" == "$lock_hash" ]] || { echo "Dependency lock changed; review before packaging" >&2; exit 1; }
(cd build && python -m esptool --chip esp32p4 merge_bin -o control-flash-0x0.bin @flash_args)
python3 "$root/tools/verify-control-merged.py" build/control-flash-0x0.bin build
cp build/control_ble_switch.bin build/control-app-0x10000.bin
(cd build && sha256sum control-flash-0x0.bin control-app-0x10000.bin > SHA256SUMS.txt)
echo "Build and image verification complete. No device flashed; review build/ artifacts."
