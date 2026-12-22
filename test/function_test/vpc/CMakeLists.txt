cmake_minimum_required(VERSION 3.0)
project(demo)
set(CMAKE_CXX_STANDARD 11)
if(CMAKE_HOST_WIN32)
    include_directories("C:\\Program Files (x86)\\alibabacloud-sdk\\include")
    link_directories("C:\\Program Files (x86)\\alibabacloud-sdk\\lib")
endif()

# note ft_build is the dir you build sdk
include_directories("../../../core/include/")
include_directories("../../../vpc/include/")

add_executable(vpc_ft
  vpc_describeNatGateways_ft.cc
  ../../../vpc/src/model/DescribeNatGatewaysRequest.cc
  ../../../vpc/src/model/DescribeNatGatewaysResult.cc
)
target_link_libraries(vpc_ft core gtest gmock_main)

set_target_properties(vpc_ft
  PROPERTIES
  OUTPUT_NAME ${TARGET_OUTPUT_NAME_PREFIX}vpc_ft
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_test(NAME vpc_ft COMMAND vpc_ft)
