if (UNIX)
# find_library (CAP_LIBRARY libcap.so.2
#               DOC "searching for libcap")
# if (NOT CAP_LIBRARY)
#  message (FATAL_ERROR "could not find libcap, aborting")
# endif (NOT CAP_LIBRARY)
 pkg_check_modules (PKG_CAP REQUIRED libcap)
endif (UNIX)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############
include_directories (${PKG_CAP_INCLUDE_DIRS})

include_directories (${ACE_INCLUDE_DIR})

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE capabilities)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_u.cpp)

add_executable (${EXECUTABLE}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE} PROPERTY FOLDER "test_u")

target_sources (${EXECUTABLE}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE}_EXE_SRCS})

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

############## next target ###############
# include (CheckLibraryExists)
# check_library_exists (pthread pthread_create "" HAVE_LIB_PTHREAD)
#set (CMAKE_THREAD_PREFER_PTHREAD ON)
#find_package (Threads)

#include (CheckLibraryExists)
#*TODO*: why isn't the function found ?
#check_library_exists (rt aio_init "" HAVE_LIB_AIO)

set (EXECUTABLE_2 capabilities_2)

set (${EXECUTABLE_2}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_u_2.cpp)

add_executable (${EXECUTABLE_2}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE_2} PROPERTY FOLDER "test_u")

target_sources (${EXECUTABLE_2}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_2}_EXE_SRCS})

#add_dependencies (${EXECUTABLE_2} ACE)

add_dependencies (${EXECUTABLE_2} Common)
add_dependencies (${EXECUTABLE_2} CommonLog)
add_dependencies (${EXECUTABLE_2} CommonTimer)

# *NOTE*: Common requires libaio.so
#target_link_libraries (${EXECUTABLE_2} rt)
# *NOTE*: Common requires libpthread.so
#target_link_libraries (${EXECUTABLE_2} pthread)
target_link_libraries (${EXECUTABLE_2} ${PKG_CAP_LIBRARIES})

target_link_libraries (${EXECUTABLE_2} ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_2} Common)
target_link_libraries (${EXECUTABLE_2} CommonLog)
target_link_libraries (${EXECUTABLE_2} CommonTimer)

# add PCH
target_precompile_headers (${EXECUTABLE_2}
                           REUSE_FROM ${EXECUTABLE})

############### installation #############
install (TARGETS ${EXECUTABLE} ${EXECUTABLE_2}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_u)

################ launchers ###############
file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
create_target_launcher (${EXECUTABLE}
                        COMMAND ${COMMAND}
                        ARGS "-l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${PROJECT_SOURCE_DIR}/modules/ACE/lib
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_u/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_2}" COMMAND_2)
create_target_launcher (${EXECUTABLE_2}
                        COMMAND ${COMMAND_2}
                        ARGS "-l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${PROJECT_SOURCE_DIR}/modules/ACE/lib
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_u/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_u/${EXECUTABLE})

add_test (NAME ${EXECUTABLE_2}_test
          COMMAND ${COMMAND_2} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_u/${EXECUTABLE})
