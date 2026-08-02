cmake_minimum_required(VERSION 3.16)

# ─── Project ─────────────────────────────────────────────────
project(KOSLoader
    VERSION   1.0.0
    LANGUAGES CXX
    DESCRIPTION "KOS Loader - ERPO | Rights: QP ENO | Server: https://enginehost.org/connect"
)

# ─── C++17 Standard ──────────────────────────────────────────
set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

# ─── Output Directories ──────────────────────────────────────
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# ─── Include Directories ─────────────────────────────────────
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}          # project root (for Utils.h, AutoPlay.h …)
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui    # imgui stub
    ${CMAKE_CURRENT_SOURCE_DIR}/game     # game/GameManager.h
    ${CMAKE_CURRENT_SOURCE_DIR}/mod      # mod/ButtonClicker.h, mod/PowerSlider.h
)

# ─── Source Files ────────────────────────────────────────────
set(KOS_SOURCES
    main.cpp
)

# Header-only / implementation headers (listed for IDE visibility)
set(KOS_HEADERS
    KOS_Loader.h
    Utils.h
    AutoPlay.h
    Prediction.h
    AutoPlay.impl.h
    imgui/imgui.h
    game/GameManager.h
    mod/ButtonClicker.h
    mod/PowerSlider.h
)

# ─── Executable Target ───────────────────────────────────────
add_executable(KOSLoader
    ${KOS_SOURCES}
    ${KOS_HEADERS}
)

# ─── Compiler Warnings ───────────────────────────────────────
if(MSVC)
    target_compile_options(KOSLoader PRIVATE /W3)
else()
    target_compile_options(KOSLoader PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ─── Optional: link system math library (Linux / Android) ────
if(UNIX)
    target_link_libraries(KOSLoader PRIVATE m)
endif()

# ─── Android NDK specific settings ───────────────────────────
# Uncomment the block below when building with the Android NDK.
#
# set(ANDROID_PLATFORM android-21)
# set(ANDROID_ABI     arm64-v8a)
#
# find_library(LOG_LIB  log)
# find_library(ANDROID_LIB android)
# target_link_libraries(KOSLoader PRIVATE ${LOG_LIB} ${ANDROID_LIB})

# ─── Install (optional) ──────────────────────────────────────
install(TARGETS KOSLoader DESTINATION bin)

# ─── Summary ─────────────────────────────────────────────────
message(STATUS "----------------------------------------------")
message(STATUS "  KOS Loader v${PROJECT_VERSION}")
message(STATUS "  Rights : QP ENO")
message(STATUS "  Server : https://enginehost.org/connect")
message(STATUS "----------------------------------------------")
