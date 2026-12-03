#!/usr/bin/env bash

# This file is part of the Aaru Data Preservation Suite.
# Copyright (c) 2019-2026 Natalia Portillo.
#
# This library is free software; you can redistribute it and/or modify
# it under the terms of the GNU Lesser General Public License as
# published by the Free Software Foundation; either version 2.1 of the
# License, or (at your option) any later version.
#
# This library is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
# Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public
# License along with this library; if not, see <http://www.gnu.org/licenses/>.

OS_NAME=`uname`

usage() {
    echo "Usage: $0 [--mac-only]"
    echo "  -m, --mac-only  Build only the macOS targets"
    echo "  -h, --help      Show this help"
}

MAC_ONLY=0
for arg in "$@"; do
    case "$arg" in
        -m|--mac-only) MAC_ONLY=1 ;;
        -h|--help) usage; exit 0 ;;
        *) echo "Unknown option: $arg" >&2; usage >&2; exit 1 ;;
    esac
done

if [[ ${MAC_ONLY} == 1 && ${OS_NAME} != Darwin ]]; then
    echo "--mac-only requires running on macOS" >&2
    exit 1
fi

mkdir -p docker

if [[ ${MAC_ONLY} == 0 ]]; then
## Android (ARM)
# Detected system processor: armv7-a
rm -f CMakeCache.txt
mkdir -p runtimes/android-arm/native
docker run --rm dockcross/android-arm >docker/dockcross-android-arm
chmod +x docker/dockcross-android-arm
docker/dockcross-android-arm cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-android-arm make
mv libAaru.Checksums.Native.so runtimes/android-arm/native/

## Android (ARM64)
# Detected system processor: aarch64
rm -f CMakeCache.txt
mkdir -p runtimes/android-arm64/native
docker run --rm dockcross/android-arm64 >docker/dockcross-android-arm64
chmod +x docker/dockcross-android-arm64
docker/dockcross-android-arm64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-android-arm64 make
mv libAaru.Checksums.Native.so runtimes/android-arm64/native/

## Android (amd64)
# Detected system processor: x86_64
rm -f CMakeCache.txt
mkdir -p runtimes/android-x64/native
docker run --rm dockcross/android-x86_64 >docker/dockcross-android-x64
chmod +x docker/dockcross-android-x64
docker/dockcross-android-x64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-android-x64 make
mv libAaru.Checksums.Native.so runtimes/android-x64/native/

## Android (x86)
# Detected system processor: i686
rm -f CMakeCache.txt
mkdir -p runtimes/android-x86/native
docker run --rm dockcross/android-x86 >docker/dockcross-android-x86
chmod +x docker/dockcross-android-x86
docker/dockcross-android-x86 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-android-x86 make
mv libAaru.Checksums.Native.so runtimes/android-x86/native/

## Linux (ARMv7-A)
# Detected system processor: arm
rm -f CMakeCache.txt
mkdir -p runtimes/linux-arm/native
docker run --rm dockcross/linux-armv7a-lts >docker/dockcross-linux-arm
chmod +x docker/dockcross-linux-arm
docker/dockcross-linux-arm cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-linux-arm make
mv libAaru.Checksums.Native.so runtimes/linux-arm/native/

## Linux (ARM64)
# Detected system processor: aarch64
rm -f CMakeCache.txt
mkdir -p runtimes/linux-arm64/native
docker run --rm dockcross/linux-arm64-lts >docker/dockcross-linux-arm64
chmod +x docker/dockcross-linux-arm64
docker/dockcross-linux-arm64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-linux-arm64 make
mv libAaru.Checksums.Native.so runtimes/linux-arm64/native/

## Linux (MIPS64) -- disabled: CRC-16/32/64 fail tests on big-endian
# Detected system processor: mips
#rm -f CMakeCache.txt
#mkdir -p runtimes/linux-mips64/native
#docker run --rm dockcross/linux-mips >docker/dockcross-linux-mips64
#chmod +x docker/dockcross-linux-mips64
#docker/dockcross-linux-mips64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
#docker/dockcross-linux-mips64 make
#mv libAaru.Checksums.Native.so runtimes/linux-mips64/native/

## Linux (ARM), musl
# Detected system processor: arm
#rm -f CMakeCache.txt
#mkdir -p runtimes/linux-musl-arm/native
#docker run --rm dockcross/linux-armv7l-musl >docker/dockcross-linux-musl-arm
#chmod +x docker/dockcross-linux-musl-arm
#docker/dockcross-linux-musl-arm cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
#docker/dockcross-linux-musl-arm make
#mv libAaru.Checksums.Native.so runtimes/linux-musl-arm/native/

## Linux (ARM64), musl
# Detected system processor: aarch64
rm -f CMakeCache.txt
mkdir -p runtimes/linux-musl-arm64/native
docker run --rm dockcross/linux-arm64-musl >docker/dockcross-linux-musl-arm64
chmod +x docker/dockcross-linux-musl-arm64
docker/dockcross-linux-musl-arm64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-linux-musl-arm64 make
mv libAaru.Checksums.Native.so runtimes/linux-musl-arm64/native/

## Linux (s390x) -- disabled: CRC-16/32/64 fail tests on big-endian
# Detected system processor: s390x
#rm -f CMakeCache.txt
#mkdir -p runtimes/linux-s390x/native
#docker run --rm dockcross/linux-s390x >docker/dockcross-linux-s390x
#chmod +x docker/dockcross-linux-s390x
#docker/dockcross-linux-s390x cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
#docker/dockcross-linux-s390x make
#mv libAaru.Checksums.Native.so runtimes/linux-s390x/native/

## Linux (amd64)
# Detected system processor: x86_64
rm -f CMakeCache.txt
mkdir -p runtimes/linux-x64/native
docker run --rm dockcross/linux-x64 >docker/dockcross-linux-x64
chmod +x docker/dockcross-linux-x64
docker/dockcross-linux-x64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-linux-x64 make
mv libAaru.Checksums.Native.so runtimes/linux-x64/native/

## Linux (x86)
# Detected system processor: i686
rm -f CMakeCache.txt
mkdir -p runtimes/linux-x86/native
docker run --rm dockcross/linux-x86 > docker/dockcross-linux-x86
chmod +x docker/dockcross-linux-x86
docker/dockcross-linux-x86 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-linux-x86 make
mv libAaru.Checksums.Native.so runtimes/linux-x86/native/

## Linux (ppc64le)
# Detected system processor: ppc64le
rm -f CMakeCache.txt
mkdir -p runtimes/linux-ppc64le/native
docker run --rm dockcross/linux-ppc64le > docker/dockcross-linux-ppc64le
chmod +x docker/dockcross-linux-ppc64le
docker/dockcross-linux-ppc64le cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-linux-ppc64le make
mv libAaru.Checksums.Native.so runtimes/linux-ppc64le/native/

## Windows (ARM)
# Detected system processor: arm
rm -f CMakeCache.txt
mkdir -p runtimes/win-arm/native
docker run --rm dockcross/windows-armv7 > docker/dockcross-win-arm
chmod +x docker/dockcross-win-arm
docker/dockcross-win-arm cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
sed -e 's/\-fPIC\s//g' ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt > link.txt
mv link.txt ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt
sed -e 's/\-fPIC\s//g' ./CMakeFiles/Aaru.Checksums.Native.dir/flags.make > flags.make
mv flags.make ./CMakeFiles/Aaru.Checksums.Native.dir/flags.make
sed -e 's/\-soname,libAaru\.Checksums\.Native\.so//g' ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt > link.txt
mv link.txt ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt
docker/dockcross-win-arm make
mv libAaru.Checksums.Native.dll runtimes/win-arm/native/

## Windows (ARM64)
# Detected system processor: aarch64
rm -f CMakeCache.txt
mkdir -p runtimes/win-arm64/native
docker run --rm dockcross/windows-arm64 > docker/dockcross-win-arm64
chmod +x docker/dockcross-win-arm64
docker/dockcross-win-arm64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
sed -e 's/\-fPIC\s//g' ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt > link.txt
mv link.txt ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt
sed -e 's/\-fPIC\s//g' ./CMakeFiles/Aaru.Checksums.Native.dir/flags.make > flags.make
mv flags.make ./CMakeFiles/Aaru.Checksums.Native.dir/flags.make
sed -e 's/\-soname,libAaru\.Checksums\.Native\.so//g' ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt > link.txt
mv link.txt ./CMakeFiles/Aaru.Checksums.Native.dir/link.txt
docker/dockcross-win-arm64 make
mv libAaru.Checksums.Native.dll runtimes/win-arm64/native/

## Windows (AMD64)
# Detected system processor: x86_64
# TODO: Requires MSVCRT.DLL
rm -f CMakeCache.txt
mkdir -p runtimes/win-x64/native
docker run --rm dockcross/windows-shared-x64 >docker/dockcross-win-x64
chmod +x docker/dockcross-win-x64
docker/dockcross-win-x64 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-win-x64 make
mv libAaru.Checksums.Native.dll runtimes/win-x64/native/

## Windows (x86)
# Detected system processor: i686
# TODO: Requires MSVCRT.DLL
rm -f CMakeCache.txt
mkdir -p runtimes/win-x86/native
docker run --rm dockcross/windows-shared-x86 > docker/dockcross-win-x86
chmod +x docker/dockcross-win-x86
docker/dockcross-win-x86 cmake -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 .
docker/dockcross-win-x86 make
mv libAaru.Checksums.Native.dll runtimes/win-x86/native/
fi

## Mac OS X (arm64 and x64)
if [[ ${OS_NAME} == Darwin ]]; then
    rm -f CMakeCache.txt

    for MAC_ARCH in x86_64 arm64; do
        case ${MAC_ARCH} in
            x86_64) MAC_RID=osx-x64 ;;
            arm64)  MAC_RID=osx-arm64 ;;
        esac

        MAC_BUILD_DIR=build-${MAC_RID}
        rm -rf "${MAC_BUILD_DIR}"
        cmake -S . -B "${MAC_BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release -DAARU_BUILD_PACKAGE=1 \
              -DAARU_MACOS_TARGET_ARCH=${MAC_ARCH} -DCMAKE_OSX_ARCHITECTURES=${MAC_ARCH} \
              -DCMAKE_SYSTEM_NAME=Darwin -DCMAKE_SYSTEM_PROCESSOR=${MAC_ARCH}
        cmake --build "${MAC_BUILD_DIR}"
        mkdir -p runtimes/${MAC_RID}/native
        mv "${MAC_BUILD_DIR}/libAaru.Checksums.Native.dylib" runtimes/${MAC_RID}/native/
        rm -rf "${MAC_BUILD_DIR}"
    done
fi

# TODO: "linux-musl-x64"
# TODO: "linux-musl-x86"
# TODO: "linux-musl-arm"

# Big-endian targets are disabled, do not package stale binaries from older builds
if [[ ${MAC_ONLY} == 0 ]]; then
    # Big-endian targets are disabled, do not package stale binaries from older builds
    rm -rf runtimes/linux-mips64 runtimes/linux-s390x

    nuget pack
fi

rm -f CMakeCache.txt
