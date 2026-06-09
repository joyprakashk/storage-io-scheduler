// Storage I/O Scheduler - Linux-native storage scheduling simulator and benchmarking utility.
// Copyright (C) 2025-2027 Joyprakash Kalita
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
//

#ifndef VERSION_H
#define VERSION_H


// Storage I/O Scheduler - Version Information
// Auto-generated during build

#define PRODUCT_NAME "Storage I/O Scheduler"
#define PRODUCT_VERSION_MAJOR 1
#define PRODUCT_VERSION_MINOR 0
#define PRODUCT_VERSION_PATCH 0
#define PRODUCT_VERSION_BUILD 0

#define PRODUCT_VERSION "1.0.0"
#define PRODUCT_VERSION_FULL "1.0.0.0"

#define PRODUCT_COMPANY "Systems Engineering"
#define PRODUCT_COPYRIGHT "Copyright (C) 2025"
#define PRODUCT_LICENSE "MIT"

// Architecture
#if defined(_WIN64) || defined(__x86_64__) || defined(__amd64__)
    #define PRODUCT_ARCHITECTURE "x64"
#elif defined(_WIN32) || defined(__i386__)
    #define PRODUCT_ARCHITECTURE "x86"
#elif defined(__aarch64__) || defined(__arm64__)
    #define PRODUCT_ARCHITECTURE "ARM64"
#else
    #define PRODUCT_ARCHITECTURE "Unknown"
#endif

// Build configuration
#ifdef NDEBUG
    #define PRODUCT_BUILD_TYPE "Release"
#else
    #define PRODUCT_BUILD_TYPE "Debug"
#endif

// Build date (set by CMake)
#ifndef BUILD_DATE
    #define BUILD_DATE __DATE__
#endif

#ifndef BUILD_TIME
    #define BUILD_TIME __TIME__
#endif

// Git information (optional, set by CMake)
#ifndef GIT_COMMIT_HASH
    #define GIT_COMMIT_HASH "unknown"
#endif

#ifndef GIT_BRANCH
    #define GIT_BRANCH "main"
#endif

// Feature flags
#define FEATURE_GUI_ENABLED
#define FEATURE_CLI_ENABLED
#define FEATURE_BENCHMARKING_ENABLED

// Helper macros
#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

#define VERSION_STRING \
    TOSTRING(PRODUCT_VERSION_MAJOR) "." \
    TOSTRING(PRODUCT_VERSION_MINOR) "." \
    TOSTRING(PRODUCT_VERSION_PATCH)

#endif // VERSION_H
