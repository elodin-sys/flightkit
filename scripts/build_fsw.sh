#!/usr/bin/env bash
# Build the Flightkit CubeSat SITL deployment.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
FSW_ROOT="${ROOT}/fsw"

cd "${FSW_ROOT}"
hfk workspace prepare --root "${FSW_ROOT}"
hfk mission build --root "${FSW_ROOT}" CubeSatSitl

echo
echo "FSW binary:"
echo "  ${FSW_ROOT}/output/missions/CubeSatSitl/CubeSatSitl/Default/Default"
