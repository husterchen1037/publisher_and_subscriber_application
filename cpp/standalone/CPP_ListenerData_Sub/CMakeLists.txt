cmake_minimum_required(VERSION 3.0)

set (PROJECT_NAME ${SUB_NAME})

project(${PROJECT_NAME})

if(NOT DEFINED ENV{RTSB_HOME})
    message(FATAL_ERROR "NOT DEFINED RTSB_HOME ENV VARIABLES")
endif()

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}/../../src
	${CMAKE_CURRENT_SOURCE_DIR}/../../generated
	$ENV{RTSB_HOME}/C++/CPPI
	$ENV{RTSB_HOME}/OS/include
	$ENV{RTSB_HOME}/DB/include
	$ENV{RTSB_HOME}/KN/include
	$ENV{RTSB_HOME}/UI/include
)

set(SRC_LIST 
	${CMAKE_CURRENT_SOURCE_DIR}/../../src/CheckStatus.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/../../src/DDSEntityManager.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/../../src/ListenerDataListener.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/../../src/ListenerDataSubscriber.cpp
)

#set(EXECUTABLE_OUTPUT_PATH
#	${CMAKE_CURRENT_SOURCE_DIR}/../../bin/$ENV{BUILD_TARGET}/$ENV{OSNAME}/$ENV{OS_DIST_NAME}/$ENV{OSARCH}/$ENV{OS_VERSION}
#)
set(EXECUTABLE_OUTPUT_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/../../bin
)


#link_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../lib/$ENV{BUILD_TARGET})
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../lib)

link_directories($ENV{RTSB_HOME}/lib/$ENV{BUILD_TARGET}//$ENV{OSNAME}/$ENV{OS_DIST_NAME}/$ENV{OSARCH}/$ENV{OS_VERSION})

add_executable(${PROJECT_NAME} ${SRC_LIST})

target_link_libraries(${PROJECT_NAME}
	${LIB_NAME}
	OS
	KN
	CPPI
)

