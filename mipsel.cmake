set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_VERSION 4.9)
set(CMAKE_SYSTEM_PROCESSOR mips)

set(TOOLCHAIN_DIR "$ENV{HOME}/toolchains/mipsel-linux-muslsf-cross"
    CACHE PATH "MIPS toolchain directory")

set(CMAKE_C_COMPILER "${TOOLCHAIN_DIR}/bin/mipsel-linux-muslsf-gcc")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_DIR}/bin/mipsel-linux-muslsf-g++")