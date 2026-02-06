cmake_minimum_required(VERSION 3.5.1)

# 通过SDK路径来查找编译工具
# set(SDK_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../SDK")


 set(SDK_ARM_TOOL_PATH "/opt/arm-anykav500-linux-uclibcgnueabi/bin")

 set(CMAKE_C_COMPILER "${SDK_ARM_TOOL_PATH}/arm-anykav500-linux-uclibcgnueabi-gcc")
 set(CMAKE_CXX_COMPILER "${SDK_ARM_TOOL_PATH}/arm-anykav500-linux-uclibcgnueabi-g++")
#set(CMAKE_C_COMPILER "arm-anykav500-linux-uclibcgnueabi-gcc")
#set(CMAKE_CXX_COMPILER "arm-anykav500-linux-uclibcgnueabi-g++")

set(PROJECT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../)

# 工程名
SET(leo_proj SRA_KEY.BIN)
project(${leo_proj})

add_definitions(
	-D_PLATFORM_800_1280=0
)

# 编译类型
SET(CMAKE_BUILD_TYPE "Release")

SET(CMAKE_C_FLAGS_RELEASE "$ENV{CXXFLAGS} -O3 -Wall -std=gnu11  ") # -Werror
SET(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -O3 -Wall -std=c++1y ") # -Werror

if(${CMAKE_BUILD_TYPE} STREQUAL "Release")
	set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -s -Os")
	set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -s -Os")
endif()

include_directories(
	${PROJECT_PATH}include/
	${PROJECT_PATH}include/anyka37d
	${PROJECT_PATH}include/common
	${PROJECT_PATH}include/tuya
	${PROJECT_PATH}share/
	${PROJECT_PATH}share/include
	${PROJECT_PATH}share/include/libxls
	${PROJECT_PATH}share/lvgl
	${PROJECT_PATH}common/
	${PROJECT_PATH}layout/
	${PROJECT_PATH}res/
)

# 添加src目录
aux_source_directory(${PROJECT_PATH}layout/ DIR_SRCS)
add_subdirectory(${PROJECT_PATH}common	${CMAKE_CURRENT_SOURCE_DIR}/common/)
add_subdirectory(${PROJECT_PATH}share	${CMAKE_CURRENT_SOURCE_DIR}/share/)

set(VAR ${VAR} lvgl)
set(VAR ${VAR} common)
set(VAR ${VAR} freetype)
set(VAR ${VAR} mad)

set(VAR ${VAR} jpeg)
set(VAR ${VAR} samplerate)

# set(VAR ${VAR} iconv)
# set(VAR ${VAR} tuya)
set(VAR ${VAR} zlib)
add_executable(${leo_proj} ${DIR_SRCS})
message("VAR : ${VAR}")
target_link_libraries(${leo_proj} ${VAR})





set(ANYKA_LIB_PATH ${PROJECT_PATH}/lib/anyka37d/)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_tde.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_mem.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_osal.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_thread.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_common.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_log.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_dbg.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_ao.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_vqe.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libakaudiofilter.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libmpi_vdec.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libakv_decode.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_vi.so)
#target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_vpss.so)
#target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_isp_sdk.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libmpi_venc.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libakv_encode.so)
target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_ai.so)

#target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libapp_its.a)
#target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_timer.a)



if(0)	# 调音所需库，不调音可以屏蔽
	
	target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libakaudiocodec.so)
	target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libapp_ats.so)
	target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libmpi_aenc.so)
	target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libmpi_adec.so)
	target_link_libraries(${leo_proj} ${ANYKA_LIB_PATH}/libplat_timer.so)
endif()


set(ANYKA_LIB_PATH ${PROJECT_PATH}/lib/tuya/)

target_link_libraries(${leo_proj} -Wl,--start-group
	${ANYKA_LIB_PATH}/libtuya_ipc.a
	${ANYKA_LIB_PATH}/libmbedtls.a
	${PROJECT_PATH}/_wasApp/lib_wasApp.a	# 个人库
	iconv
	tuya
	xls
	-Wl,--end-group)
