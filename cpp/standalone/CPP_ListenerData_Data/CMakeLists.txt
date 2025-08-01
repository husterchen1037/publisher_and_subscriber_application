cmake_minimum_required(VERSION 3.0)

set (PROJECT_NAME ${LIB_NAME})

project(${PROJECT_NAME})

if(NOT DEFINED ENV{RTSB_HOME})
    message(FATAL_ERROR "NOT DEFINED RTSB_HOME ENV VARIABLES")
endif()

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}/../../generated
	$ENV{RTSB_HOME}/C++/CPPI
	$ENV{RTSB_HOME}/OS/include
	$ENV{RTSB_HOME}/DB/include
	$ENV{RTSB_HOME}/KN/include
	$ENV{RTSB_HOME}/UI/include
)

execute_process(
        COMMAND idlpp -I "$ENV{RTSB_HOME}/etc/idl" -l cpp -d ${CMAKE_CURRENT_SOURCE_DIR}/../../generated ${CMAKE_CURRENT_SOURCE_DIR}/../../../idl/${PARENT_NAME}.idl
)

file(GLOB SRC_LIST ${CMAKE_CURRENT_SOURCE_DIR}/../../generated/*.cpp)

#set(LIBRARY_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/$ENV{BUILD_TARGET})
set(LIBRARY_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../lib)

link_directories($ENV{RTSB_HOME}/lib/$ENV{BUILD_TARGET}/$ENV{OSNAME}/$ENV{OS_DIST_NAME}/$ENV{OSARCH}/$ENV{OS_VERSION})

add_library(${PROJECT_NAME} STATIC ${SRC_LIST})

target_link_libraries(${PROJECT_NAME}
	OS
	KN
	CPPI
)

