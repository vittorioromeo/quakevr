#!/bin/bash
# Keep the existing suite name. Compare Vulkan desktop and the Quest device
# profile with synchronization validation, on both eyes and all cube faces.
set -o pipefail
AGENT=${1:-vulkan}
source "$(dirname "$0")/qvrtest.sh"
python -u "$TREE/Misc/quakevr/vulkan/mobile_render.py" "$AGENT" | sed 's/^mobile_render:/gles_render:/'
