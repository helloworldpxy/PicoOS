#!/bin/bash
# PicoOS 构建脚本 / Build Script
#
# 版本/Version: v0.1
# 开发者/Developer: helloworldpxy
# 许可证/License: MIT
#
# 用法/Usage:
#   ./tools/build.sh          - 完整构建 / Full build
#   ./tools/build.sh clean    - 清理 / Clean
#   ./tools/build.sh flash    - 烧录 / Flash
#   ./tools/build.sh monitor  - 串口监控 / Serial monitor

set -e

# 项目根目录 / Project root directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_DIR/build"

# 颜色输出 / Color output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

print_info() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

print_warn() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 检查工具链 / Check toolchain
check_toolchain() {
    if ! command -v arm-none-eabi-gcc &> /dev/null; then
        print_error "arm-none-eabi-gcc not found!"
        echo "Install with: sudo apt install gcc-arm-none-eabi"
        exit 1
    fi
    print_info "Toolchain: $(arm-none-eabi-gcc --version | head -1)"
}

# 构建 / Build
do_build() {
    print_info "Building PicoOS v0.1..."
    cd "$PROJECT_DIR"
    make clean
    make
    print_info "Build complete!"
}

# 清理 / Clean
do_clean() {
    print_info "Cleaning build directory..."
    cd "$PROJECT_DIR"
    make clean
    print_info "Clean complete!"
}

# 烧录 / Flash
do_flash() {
    local UF2_FILE="$BUILD_DIR/picosis.uf2"
    if [ ! -f "$UF2_FILE" ]; then
        print_error "UF2 file not found: $UF2_FILE"
        print_info "Run './tools/build.sh' first to build."
        exit 1
    fi

    if command -v picotool &> /dev/null; then
        print_info "Flashing via picotool..."
        picotool load "$UF2_FILE"
        picotool reboot
        print_info "Flash complete!"
    else
        print_warn "picotool not found. Please flash manually:"
        echo "  1. Hold BOOTSEL button on Pico 2W"
        echo "  2. Connect USB to computer"
        echo "  3. Copy $UF2_FILE to RPI-RP2350 drive"
    fi
}

# 串口监控 / Serial monitor
do_monitor() {
    local PORT="/dev/ttyACM0"
    local BAUD="115200"

    # 检查串口设备 / Check serial port
    if [ ! -e "$PORT" ]; then
        PORT="/dev/ttyUSB0"
        if [ ! -e "$PORT" ]; then
            print_error "No serial port found!"
            echo "  Check USB connection or install drivers."
            exit 1
        fi
    fi

    print_info "Connecting to $PORT at $BAUD baud..."

    if command -v picocom &> /dev/null; then
        picocom -b "$BAUD" "$PORT"
    elif command -v screen &> /dev/null; then
        screen "$PORT" "$BAUD"
    else
        print_error "No serial monitor found!"
        echo "  Install picocom: sudo apt install picocom"
        echo "  Or use screen: screen $PORT $BAUD"
        exit 1
    fi
}

# 显示帮助 / Show help
show_help() {
    echo "PicoOS Build Script v0.1"
    echo ""
    echo "Usage: $0 [command]"
    echo ""
    echo "Commands:"
    echo "  (none)    - Build project / 构建项目"
    echo "  clean     - Clean build / 清理构建"
    echo "  flash     - Flash to device / 烧录到设备"
    echo "  monitor   - Serial monitor / 串口监控"
    echo "  help      - Show this help / 显示帮助"
    echo ""
    echo "Examples:"
    echo "  $0              # Build / 构建"
    echo "  $0 flash        # Build and flash / 构建并烧录"
    echo "  $0 monitor      # Connect to serial / 连接串口"
}

# 主函数 / Main function
main() {
    check_toolchain

    case "${1:-}" in
        clean)
            do_clean
            ;;
        flash)
            do_build
            do_flash
            ;;
        monitor)
            do_monitor
            ;;
        help|-h|--help)
            show_help
            ;;
        "")
            do_build
            ;;
        *)
            print_error "Unknown command: $1"
            show_help
            exit 1
            ;;
    esac
}

main "$@"
