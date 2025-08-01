cmake_minimum_required(VERSION 3.0)

set(PARENT_NAME ListenerData)

set(LIB_NAME CPP_${PARENT_NAME}_Data)
set(PUB_NAME CPP_${PARENT_NAME}_Pub)
set(SUB_NAME CPP_${PARENT_NAME}_Sub)

add_subdirectory(${LIB_NAME})
add_subdirectory(${PUB_NAME})
add_subdirectory(${SUB_NAME})
