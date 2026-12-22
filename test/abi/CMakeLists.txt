cmake_minimum_required(VERSION 3.18)
file(STRINGS "${SDK_ROOT}/VERSION" sdk_version)
project(openapi_core_abi VERSION ${sdk_version} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)
find_package(CURL REQUIRED)
find_package(Threads REQUIRED)
find_path(JSONCPP_INCLUDE_DIR json/json.h PATH_SUFFIXES jsoncpp REQUIRED)
find_library(JSONCPP_LIBRARY jsoncpp REQUIRED)

# Build the same production source list with platform dependencies discovered
# by CMake. This harness also runs on macOS with Homebrew libraries.
file(STRINGS "${SDK_ROOT}/core/CMakeLists.txt" core_entries REGEX "^[ \t]+src/[^ \t]+\\.cc$")
foreach(entry IN LISTS core_entries)
  string(STRIP "${entry}" entry)
  list(APPEND core_sources "${SDK_ROOT}/core/${entry}")
endforeach()
add_library(core SHARED ${core_sources})
configure_file("${SDK_ROOT}/core/src/Config.h.in" generated/Config.h @ONLY)
target_compile_definitions(core PUBLIC ALIBABACLOUD_SHARED PRIVATE ALIBABACLOUD_CORE_LIBRARY)
target_include_directories(core PUBLIC "${SDK_ROOT}/core/include" "${CMAKE_CURRENT_BINARY_DIR}/generated"
  PRIVATE "${JSONCPP_INCLUDE_DIR}")
target_link_libraries(core PRIVATE OpenSSL::Crypto CURL::libcurl "${JSONCPP_LIBRARY}" Threads::Threads)
if(NOT APPLE)
  find_library(UUID_LIBRARY uuid REQUIRED)
  target_link_libraries(core PRIVATE "${UUID_LIBRARY}")
endif()

add_library(aps SHARED
  "${SDK_ROOT}/aps/src/ApsClient.cc"
  "${SDK_ROOT}/aps/src/model/GetFxCustomerTypeRequest.cc"
  "${SDK_ROOT}/aps/src/model/GetFxCustomerTypeResult.cc")
target_include_directories(aps PUBLIC "${SDK_ROOT}/aps/include" PRIVATE "${JSONCPP_INCLUDE_DIR}")
target_link_libraries(aps PUBLIC core PRIVATE "${JSONCPP_LIBRARY}")

add_executable(abi_fixture abi_fixture.cc)
target_link_libraries(abi_fixture PRIVATE aps)
if(ABI_LEGACY)
  target_compile_definitions(abi_fixture PRIVATE ABI_LEGACY)
endif()
