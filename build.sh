#!/usr/bin/bash

# Keyboard name
KEYBOARD="cornedeon_pointer"
BOARD="nice_nano//zmk"

# Paths
WORKSPACE_DIR="/workspaces/zmk"
pushd ${WORKSPACE_DIR}
trap "popd" EXIT
KEYBOARD_DIR="zmk-${KEYBOARD//_/-}"
CONFIG_DIR="${WORKSPACE_DIR}/${KEYBOARD_DIR}/config"
MODULES_DIR="${WORKSPACE_DIR}/${KEYBOARD_DIR};${WORKSPACE_DIR}/ext/zmk-ps2-mouse-trackpoint-driver"
OUTPUT_DIR="${WORKSPACE_DIR}/${KEYBOARD_DIR}/firmware"

if [ -z "$1" ]; then
    echo "X: shield name not specified."
    echo "Usage: $0 <shield_name>"
    exit 1
fi

SHIELD="${KEYBOARD}_$1"
BUILD_SHIELD="${SHIELD}"
#SNIPPETS=""
#SNIPPETS="-S zmk-usb-logging"

if [ "$1" = "right-central" ]; then
    SNIPPETS="-S studio-rpc-usb-uart"
    SCONFIG="-DCONFIG_ZMK_STUDIO=y -DCONFIG_ZMK_STUDIO_LOCKING=n"
fi

if [ "$1" = "prospector" ]; then
    BUILD_SHIELD="${SHIELD};prospector_adapter"
    MODULES_DIR="${MODULES_DIR};${WORKSPACE_DIR}/ext/prospector-zmk-module"
fi

if [ "$1" = "yads" ]; then
    BUILD_SHIELD="${SHIELD};dongle_screen"
    MODULES_DIR="${MODULES_DIR};${WORKSPACE_DIR}/ext/zmk-dongle-screen"
fi


echo "=== Build: ${BOARD} / ${SHIELD} | ${SNIPPETS} ==="

west build -s app -p -b ${BOARD} ${SNIPPETS} -- \
  -DSHIELD="$BUILD_SHIELD" \
  -DZMK_CONFIG="$CONFIG_DIR" \
  -DZMK_EXTRA_MODULES="$MODULES_DIR" \
  ${SCONFIG}

if [ $? -ne 0 ]; then
    echo "X: build error"
    exit 1
fi

mkdir -p "$OUTPUT_DIR"
SOURCE_FILE="build/zephyr/zmk.uf2"
TARGET_FILE="$OUTPUT_DIR/zmk_${SHIELD}.uf2"

if [ -f "$SOURCE_FILE" ]; then
    cp "$SOURCE_FILE" "$TARGET_FILE"
    echo "=== Success! uf2 copied to: $TARGET_FILE ==="
else
    echo "x: ${SOURCE_FILE} not found"
    exit 1
fi
