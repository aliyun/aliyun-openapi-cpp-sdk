#
# Copyright 2009-2017 Alibaba Cloud All rights reserved.
# 
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# 
#      http://www.apache.org/licenses/LICENSE-2.0
# 
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

set(public_header_dir ${CMAKE_CURRENT_SOURCE_DIR}/../include)

set(promotion_public_header 
	include/alibabacloud/promotion/PromotionClient.h
	include/alibabacloud/promotion/PromotionExport.h )

set(promotion_public_header_model 
	include/alibabacloud/promotion/model/CheckCodeRequest.h
	include/alibabacloud/promotion/model/CheckCodeResult.h
	include/alibabacloud/promotion/model/ClaimCodeRequest.h
	include/alibabacloud/promotion/model/ClaimCodeResult.h
	include/alibabacloud/promotion/model/FindCodeRequest.h
	include/alibabacloud/promotion/model/FindCodeResult.h
	include/alibabacloud/promotion/model/FindLatestUserCodeRequest.h
	include/alibabacloud/promotion/model/FindLatestUserCodeResult.h
	include/alibabacloud/promotion/model/GetClickDetailRequest.h
	include/alibabacloud/promotion/model/GetClickDetailResult.h
	include/alibabacloud/promotion/model/GetPromotionClickDetailRequest.h
	include/alibabacloud/promotion/model/GetPromotionClickDetailResult.h
	include/alibabacloud/promotion/model/SaveCodeCommonUseLogRequest.h
	include/alibabacloud/promotion/model/SaveCodeCommonUseLogResult.h )

set(promotion_src 
	src/PromotionClient.cc
	src/model/CheckCodeRequest.cc
	src/model/CheckCodeResult.cc
	src/model/ClaimCodeRequest.cc
	src/model/ClaimCodeResult.cc
	src/model/FindCodeRequest.cc
	src/model/FindCodeResult.cc
	src/model/FindLatestUserCodeRequest.cc
	src/model/FindLatestUserCodeResult.cc
	src/model/GetClickDetailRequest.cc
	src/model/GetClickDetailResult.cc
	src/model/GetPromotionClickDetailRequest.cc
	src/model/GetPromotionClickDetailResult.cc
	src/model/SaveCodeCommonUseLogRequest.cc
	src/model/SaveCodeCommonUseLogResult.cc )

add_library(promotion ${LIB_TYPE}
	${promotion_public_header}
	${promotion_public_header_model}
	${promotion_src})

set_target_properties(promotion
	PROPERTIES
	LINKER_LANGUAGE CXX
	ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
	LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
	RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
	OUTPUT_NAME ${TARGET_OUTPUT_NAME_PREFIX}promotion
	)

if(${LIB_TYPE} STREQUAL "SHARED")
	set_target_properties(promotion
		PROPERTIES
		DEFINE_SYMBOL ALIBABACLOUD_PROMOTION_LIBRARY)
endif()

target_include_directories(promotion
	PRIVATE include
		${CMAKE_SOURCE_DIR}/core/include
	)
target_link_libraries(promotion
	core)

if(CMAKE_HOST_WIN32)
	ExternalProject_Get_Property(jsoncpp INSTALL_DIR)
	set(jsoncpp_install_dir ${INSTALL_DIR})
	add_dependencies(promotion
		jsoncpp)
	target_include_directories(promotion
		PRIVATE	${jsoncpp_install_dir}/include)
	target_link_libraries(promotion
		${jsoncpp_install_dir}/lib/jsoncpp.lib)
	set_target_properties(promotion
    	PROPERTIES
    		COMPILE_OPTIONS "/bigobj")
else()
	target_include_directories(promotion
		PRIVATE /usr/include/jsoncpp)
	target_link_libraries(promotion
		jsoncpp)
endif()

install(FILES ${promotion_public_header}
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/alibabacloud/promotion)
install(FILES ${promotion_public_header_model}
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/alibabacloud/promotion/model)
install(TARGETS promotion
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	)