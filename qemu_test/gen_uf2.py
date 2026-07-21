#!/usr/bin/env python3
"""
gen_uf2.py - 精确匹配 Pico SDK UF2 格式的生成器
Generate UF2 files that match the format of working Pico SDK UF2s.

关键区别 vs picotool v2.3.0:
  1. 不添加 --abs-block (0x10ffff00 垃圾数据)
  2. family ID = 0 (universal format, matches hello_universal)
  3. block 大小 = 256 bytes
  4. flags = 0x2000 (family ID present)
"""
import struct
import sys
import os

UF2_MAGIC_START = 0x0A324655
UF2_MAGIC_END   = 0x9E5D5157
BLOCK_SIZE      = 256  # payload bytes per UF2 block

def read_elf_segments(elf_path):
    """
    从 ELF 文件读取 LOAD segment，使用 LMA（物理加载地址）作为 flash 地址。
    对于 MCU 固件:
      - Flash 段: VMA = LMA（代码在 flash 中运行）
      - RAM 段 (.data): VMA=RAM, LMA=flash（数据存在 flash 中，启动时复制到 RAM）
    UF2 只应包含 flash 内容（LMA 地址）。
    """
    import subprocess
    # 使用 objdump 获取 section 信息（包含 LMA）
    result = subprocess.run(
        ["arm-none-eabi-objdump", "-h", elf_path],
        capture_output=True, text=True
    )

    flash_sections = {}
    for line in result.stdout.split("\n"):
        parts = line.split()
        if len(parts) >= 7 and parts[0].isdigit():
            idx = int(parts[0])
            name = parts[1]
            size = int(parts[2], 16)
            vma = int(parts[3], 16)
            lma = int(parts[4], 16)
            if size > 0 and name not in (".debug_info", ".debug_abbrev", ".debug_line",
                                           ".debug_str", ".debug_frame", ".debug_aranges",
                                           ".comment", ".ARM.attributes", ".debug_rnglists",
                                           ".debug_loclists", ".debug_line_str"):
                # 只包含 flash 地址范围内的 section (0x10000000 - 0x10FFFFFFF)
                if 0x10000000 <= lma < 0x11000000:
                    flash_sections[lma] = (name, size)

    # 读取 ELF 二进制数据
    with open(elf_path, "rb") as f:
        elf_data = f.read()

    # 使用 arm-none-eabi-objcopy 提取每个 flash section 的内容
    segments = {}
    for lma, (name, size) in sorted(flash_sections.items()):
        result = subprocess.run(
            ["arm-none-eabi-objcopy", "-O", "binary",
             "-j", name, "--only-section", name, elf_path, "/dev/stdout"],
            capture_output=True
        )
        if result.returncode == 0 and len(result.stdout) > 0:
            segments[lma] = result.stdout

    # 如果 objcopy 方式失败，回退到 ELF program headers
    if not segments:
        with open(elf_path, "rb") as f:
            data = f.read()
        e_phoff = struct.unpack_from("<I", data, 28)[0]
        e_phentsize = struct.unpack_from("<H", data, 42)[0]
        e_phnum = struct.unpack_from("<H", data, 44)[0]
        for i in range(e_phnum):
            off = e_phoff + i * e_phentsize
            p_type = struct.unpack_from("<I", data, off)[0]
            p_offset = struct.unpack_from("<I", data, off + 4)[0]
            p_paddr = struct.unpack_from("<I", data, off + 12)[0]
            p_filesz = struct.unpack_from("<I", data, off + 16)[0]
            if p_type == 1 and p_filesz > 0 and 0x10000000 <= p_paddr < 0x11000000:
                segments[p_paddr] = data[p_offset:p_offset + p_filesz]

    return [(lma, content) for lma, content in sorted(segments.items())]
    
    return segments


def make_uf2(segments, output_path, family_id=0):
    """
    生成 UF2 文件。
    family_id=0 → universal format (匹配 hello_universal)
    """
    # 将 segments 合并到一个连续的 flash 映射中
    flash_map = {}
    for vaddr, content in segments:
        for i, b in enumerate(content):
            flash_map[vaddr + i] = b

    # 按地址排序
    addrs = sorted(flash_map.keys())
    if not addrs:
        print("错误：没有数据可写入")
        return

    base_addr = addrs[0]
    end_addr = addrs[-1] + 1
    
    # 按 BLOCK_SIZE 分块
    blocks = []
    offset = base_addr
    while offset < end_addr:
        payload = bytearray(BLOCK_SIZE)
        for i in range(BLOCK_SIZE):
            addr = offset + i
            if addr in flash_map:
                payload[i] = flash_map[addr]
            else:
                payload[i] = 0xFF  # 未填充的 flash

        # 跳过全 0xFF 的块
        if all(b == 0xFF for b in payload):
            offset += BLOCK_SIZE
            continue

        blocks.append((offset, bytes(payload)))
        offset += BLOCK_SIZE

    total_blocks = len(blocks)
    print(f"生成 UF2: {total_blocks} 个 block, 地址范围 0x{base_addr:08x}-0x{end_addr:08x}")
    print(f"  family_id = 0x{family_id:08x} ({'universal' if family_id == 0 else hex(family_id)})")

    # 写入 UF2 文件
    with open(output_path, "wb") as f:
        for block_no, (addr, payload) in enumerate(blocks):
            # UF2 block header (32 bytes)
            flags = 0x2000  # family ID present
            header = struct.pack("<IIIIIIII",
                UF2_MAGIC_START,
                flags,
                addr,
                BLOCK_SIZE,
                block_no,
                total_blocks,
                0,  # data_size (reserved for family)
                family_id
            )
            # header 只有 28 字节有效 + 4 字节 padding
            # 实际 UF2 格式: magic(4) + flags(4) + target(4) + payload_size(4) + block_no(4) + total_blocks(4) + data_size(4)
            # 然后 32 bytes 保留区域（前 4 字节是 file_size 或 family_id）
            header = bytearray(512)
            struct.pack_into("<I", header, 0, UF2_MAGIC_START)
            struct.pack_into("<I", header, 4, UF2_MAGIC_END)
            struct.pack_into("<I", header, 8, flags)
            struct.pack_into("<I", header, 12, addr)
            struct.pack_into("<I", header, 16, BLOCK_SIZE)
            struct.pack_into("<I", header, 20, block_no)
            struct.pack_into("<I", header, 24, total_blocks)
            struct.pack_into("<I", header, 28, 0)  # file_size
            header[32:32+BLOCK_SIZE] = payload
            struct.pack_into("<I", header, 504, family_id)
            struct.pack_into("<I", header, 508, UF2_MAGIC_END)

            f.write(header)

    file_size = os.path.getsize(output_path)
    print(f"  文件大小: {file_size} bytes ({file_size // 512} blocks)")


def main():
    if len(sys.argv) < 3:
        print(f"用法: {sys.argv[0]} <input.elf> <output.uf2> [family_id]")
        print(f"  family_id: 0=universal(default), rp2350-arm-s=0xe48bff56")
        sys.exit(1)

    elf_path = sys.argv[1]
    output_path = sys.argv[2]
    family_id = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0

    segments = read_elf_segments(elf_path)
    print(f"从 ELF 读取到 {len(segments)} 个 LOAD segment")
    for vaddr, content in segments:
        print(f"  0x{vaddr:08x}: {len(content)} bytes")

    make_uf2(segments, output_path, family_id)


if __name__ == "__main__":
    main()
