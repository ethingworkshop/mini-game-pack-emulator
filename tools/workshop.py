#!/usr/bin/env python3
"""Mini Game Pack용 ROM을 패키징하고 ESP32-S3에 기록합니다."""

import argparse
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib

from mkfw import create_image, get_partitions

ROOT = Path(__file__).resolve().parent.parent
TARGET = "mini-game-pack"
TARGET_DIR = ROOT / "components" / "retro-go" / "targets" / TARGET
IDF_VERSION = "v5.3.6"
VFS_SIZE = 2 * 1024 * 1024
VFS_OFFSET = 0x210000
APP_SIZE = 1024 * 1024
OUTPUT_DIR = ROOT / "build" / "workshop"
FOOTER = struct.Struct("<8s28s28s28sII156s")
IMAGE_SIZE = VFS_OFFSET + VFS_SIZE + FOOTER.size


def run(*args, cwd=ROOT, env=None):
    command = [os.fspath(arg) for arg in args]
    print(subprocess.list2cmdline(command), flush=True)
    subprocess.run(command, cwd=cwd, env=env, check=True)


def idf_environment():
    idf_path = os.environ.get("IDF_PATH")
    if not idf_path:
        raise ValueError("ESP-IDF v5.3.6 터미널에서 이 명령을 실행하세요. docs/installation.md를 참고하세요.")
    idf = Path(idf_path)
    idf_py = idf / "tools" / "idf.py"
    if not idf_py.is_file():
        raise ValueError(f"IDF_PATH에서 idf.py를 찾을 수 없습니다. ({idf_path})")
    version = subprocess.check_output([sys.executable, idf_py, "--version"], cwd=ROOT, text=True)
    if f"ESP-IDF {IDF_VERSION}" not in version.splitlines():
        raise ValueError(f"ESP-IDF {IDF_VERSION}이 필요합니다. 감지된 버전은 {version.strip()}입니다.")
    for tool in ("cmake", "ninja", "xtensa-esp32s3-elf-gcc"):
        if not shutil.which(tool):
            raise ValueError(f"'{tool}'을 찾을 수 없습니다. ESP-IDF 설치 및 활성화 상태를 확인하세요.")
    return idf


def read_rom(path):
    suffix = path.suffix.lower()
    if suffix not in (".gb", ".gbc") or not path.is_file():
        raise ValueError("GB Studio에서 내보낸 .gb 또는 .gbc 파일을 지정하세요.")
    with path.open("rb") as rom_file:
        rom = rom_file.read(VFS_SIZE)
    if not 32768 <= len(rom) < VFS_SIZE:
        raise ValueError("ROM 파일 크기가 올바르지 않거나 2 MiB 저장소에 들어갈 수 없습니다.")
    checksum = (-sum(rom[0x134:0x14D]) - 25) & 0xFF
    if rom[0x14D] != checksum:
        raise ValueError("ROM 헤더 검사가 실패했습니다. GB Studio에서 ROM을 다시 내보내세요.")
    size_code = rom[0x148]
    if size_code < 9:
        expected_size = 32768 << size_code
    else:
        expected_size = {0x52: 72 * 16384, 0x53: 80 * 16384, 0x54: 96 * 16384}.get(size_code)
    if len(rom) != expected_size:
        raise ValueError("ROM 크기가 헤더의 용량 정보와 다릅니다. GB Studio에서 다시 내보내세요.")
    stem = re.sub(r"[^A-Za-z0-9_-]+", "-", path.stem).strip("-_")[:48] or "game"
    if re.fullmatch(r"(?i:con|prn|aux|nul|com[0-9]|lpt[0-9])", stem):
        stem = f"game-{stem}"
    return rom, stem, suffix[1:]


def build_fat(idf, temp, rom, filename, system):
    fatfs = idf / "components" / "fatfs"
    stage = temp / "stage"
    rom_folder = stage / "roms" / system
    rom_folder.mkdir(parents=True)
    (rom_folder / filename).write_bytes(rom)

    fat_image = temp / "vfs.img"
    run(sys.executable, fatfs / "wl_fatfsgen.py", stage,
        "--output_file", fat_image, "--partition_size", str(VFS_SIZE),
        "--sector_size", "4096", "--long_name_support")
    if fat_image.stat().st_size != VFS_SIZE:
        raise ValueError("생성한 파일 시스템의 크기가 파티션과 일치하지 않습니다.")

    extracted = temp / "extracted"
    extracted.mkdir()
    run(sys.executable, fatfs / "fatfsparse.py", fat_image, "--long-name-support", cwd=extracted)
    files = [path for path in extracted.rglob("*") if path.is_file()]
    expected = f"roms/{system}/{filename}".casefold()
    if (len(files) != 1 or files[0].relative_to(extracted / "Espressif").as_posix().casefold() != expected
            or files[0].read_bytes() != rom):
        raise ValueError("플래시 이미지에서 원래 ROM을 확인할 수 없습니다.")
    return fat_image


def build_firmware(idf, temp):
    env = dict(os.environ, IDF_TARGET="esp32s3", SDKCONFIG_DEFAULTS=str(TARGET_DIR / "sdkconfig"))
    for app in ("launcher", "retro-core"):
        run(sys.executable, idf / "tools" / "idf.py", "-B", temp / app,
            "-D", f"SDKCONFIG={temp / (app + '.sdkconfig')}",
            "-D", f"RG_PROJECT_APP={app}", "-D", "RG_PROJECT_VER=workshop",
            "-D", "RG_BUILD_TARGET=RG_TARGET_MINI_GAME_PACK",
            "app", *(["bootloader"] if app == "launcher" else []), cwd=ROOT / app, env=env)
        if (temp / app / f"{app}.bin").stat().st_size > APP_SIZE:
            raise ValueError(f"{app}의 빌드 결과가 1 MiB 파티션에 들어가지 않습니다.")


def verify_image(image):
    if len(image) != IMAGE_SIZE or image[0] != 0xE9:
        raise ValueError("Mini Game Pack용 전체 이미지의 크기 또는 부트로더가 올바르지 않습니다.")
    magic, _, _, target, _, crc, _ = FOOTER.unpack_from(image, len(image) - FOOTER.size)
    if magic != b"RG_IMG_0" or target.rstrip(b"\0") != TARGET.encode():
        raise ValueError("Mini Game Pack용 이미지 파일을 지정하세요.")
    if zlib.crc32(memoryview(image)[:-FOOTER.size]) != crc:
        raise ValueError("이미지 검사값이 일치하지 않습니다. ROM에서 이미지를 다시 빌드하세요.")
    partition = struct.unpack_from("<2sBBII16sI", image, 0x8000 + 5 * 32)
    if partition[:6] != (b"\xaa\x50", 1, 129, VFS_OFFSET, VFS_SIZE, b"vfs".ljust(16, b"\0")):
        raise ValueError("이미지의 게임 저장소 파티션이 워크숍 설정과 일치하지 않습니다.")


def build(path):
    rom, stem, system = read_rom(path)
    idf = idf_environment()
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    output = OUTPUT_DIR / f"{stem}-{TARGET}.img"
    with tempfile.TemporaryDirectory(prefix="work-", dir=OUTPUT_DIR) as directory:
        temp = Path(directory)
        fat_image = build_fat(idf, temp, rom, f"{stem}.{system}", system)
        build_firmware(idf, temp)
        partitions = get_partitions([
            "0", "16", str(APP_SIZE), "launcher", str(temp / "launcher" / "launcher.bin"),
            "0", "17", str(APP_SIZE), "retro-core", str(temp / "retro-core" / "retro-core.bin"),
            "1", "129", str(VFS_SIZE), "vfs", str(fat_image),
        ], 0x10000)
        image = create_image("esp32s3", partitions, temp / "launcher" / "bootloader" / "bootloader.bin",
                             "Retro-Go", "workshop", TARGET)
        verify_image(image)
        if image[VFS_OFFSET:VFS_OFFSET + VFS_SIZE] != fat_image.read_bytes():
            raise ValueError("게임 저장소를 전체 이미지에서 확인할 수 없습니다.")
        staged_output = temp / output.name
        staged_output.write_bytes(image)
        staged_output.replace(output)
    print(f"이미지 생성 및 ROM 검증 완료 — {output.relative_to(ROOT)}", flush=True)


def flash(args):
    with args.image.open("rb") as image_file:
        image = image_file.read(IMAGE_SIZE + 1)
    verify_image(image)
    print("기기의 기존 펌웨어, 게임, 저장 데이터와 설정을 덮어씁니다.", flush=True)
    # Use the same bytes that were verified even if the original file changes.
    with tempfile.TemporaryDirectory(prefix="mini-game-pack-") as directory:
        staged_image = Path(directory) / "firmware.img"
        staged_image.write_bytes(image)
        run(sys.executable, "-m", "esptool", "--chip", "esp32s3", "--port", args.port,
            "--baud", str(args.baud), "write_flash", "--flash_size", "detect", "0x0", staged_image)
    print("기록 완료. 기기의 게임 목록에서 A 버튼으로 게임을 실행하세요.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("doctor", help="ESP-IDF 환경과 연결 가능한 직렬 포트 확인")
    build_cmd = commands.add_parser("build", help="ROM 하나를 포함한 전체 플래시 이미지 만들기")
    build_cmd.add_argument("rom", type=Path)
    flash_cmd = commands.add_parser("flash", help="검증된 전체 이미지를 기기에 기록")
    flash_cmd.add_argument("image", type=Path)
    flash_cmd.add_argument("--port", required=True)
    flash_cmd.add_argument("--baud", type=int, choices=(115200, 460800), default=115200)
    args = parser.parse_args()

    try:
        if args.command == "doctor":
            idf_environment()
            run(sys.executable, "-m", "esptool", "version")
            print("빌드 도구 확인 완료. 아래 목록에서 기기를 연결할 때 나타나는 포트를 확인하세요.", flush=True)
            run(sys.executable, "-m", "serial.tools.list_ports")
        elif args.command == "build":
            build(args.rom)
        else:
            flash(args)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"오류 — {error}\n위 출력과 docs/troubleshooting.md를 확인하세요.\n")


if __name__ == "__main__":
    main()
