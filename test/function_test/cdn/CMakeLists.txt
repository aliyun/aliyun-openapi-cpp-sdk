cmake_minimum_required(VERSION 3.0)
project(demo)
set(CMAKE_CXX_STANDARD 11)
if(CMAKE_HOST_WIN32)
    include_directories("C:\\Program Files (x86)\\alibabacloud-sdk\\include")
    link_directories("C:\\Program Files (x86)\\alibabacloud-sdk\\lib")
endif()

include_directories("../../../core/include/")
include_directories("../../../cdn/include/")

add_executable(cdn_ft
  cdn_describeCdnService_ft.cc
  ../../../cdn/src/model/DescribeCdnServiceRequest.cc
  ../../../cdn/src/model/DescribeCdnServiceResult.cc
)
target_link_libraries(cdn_ft core gtest gmock_main)

set_target_properties(cdn_ft
  PROPERTIES
  OUTPUT_NAME ${TARGET_OUTPUT_NAME_PREFIX}cdn_ft
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_test(NAME cdn_ft COMMAND cdn_ft)
