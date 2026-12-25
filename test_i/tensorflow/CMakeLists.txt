include (tensorflow)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############

if (TENSORFLOW_SUPPORT)
 if (NOT TENSORFLOW_CC_SUPPORT)
  include_directories (${tensorflow_INCLUDE_DIRS})
 endif (NOT TENSORFLOW_CC_SUPPORT)
endif (TENSORFLOW_SUPPORT)
if (TENSORFLOW_CC_SUPPORT)
#*WARNING*: the includes for Tensorflow C API conflict with the ones from the Tensorflow C++ API... :-(
 include_directories (${tensorflow_cc_INCLUDE_DIRS})
endif (TENSORFLOW_CC_SUPPORT)

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE tensorflow)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i.cpp)

add_executable (${EXECUTABLE}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE} PROPERTY FOLDER "test_i")

target_sources (${EXECUTABLE}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE}_EXE_SRCS})

#add_dependencies (${EXECUTABLE} ACE)

add_dependencies (${EXECUTABLE} Common)
add_dependencies (${EXECUTABLE} CommonLog)
add_dependencies (${EXECUTABLE} CommonTimer)

add_dependencies (${EXECUTABLE} Common_Test_I)

if (TENSORFLOW_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${tensorflow_LIBRARIES})
endif (TENSORFLOW_SUPPORT)
if (TENSORFLOW_CC_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${tensorflow_cc_LIBRARIES})
endif (TENSORFLOW_CC_SUPPORT)

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)

target_link_libraries (${EXECUTABLE} PUBLIC Common_Test_I)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PUBLIC stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
if (WIN32)
 if (DEFINED ENV{LIB_ROOT})
  file (TO_NATIVE_PATH $ENV{LIB_ROOT} LIB_ROOT)
  string (REPLACE "\\" "\\\\" LIB_ROOT ${LIB_ROOT})
 endif (DEFINED ENV{LIB_ROOT})
# if (TENSORFLOW_SUPPORT)
#  install (FILES ${LIB_ROOT}/tensorflow/lib/tensorflow.dll
#           DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
# endif (TENSORFLOW_SUPPORT)
# if (TENSORFLOW_CC_SUPPORT)
#  install (FILES ${LIB_ROOT}/tensorflow_cc/tensorflow_cc.dll
#           DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
# endif (TENSORFLOW_CC_SUPPORT)
endif (WIN32)

################ launchers ###############
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}" COMMAND)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-l -m 0 -t"
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${PROJECT_SOURCE_DIR}/modules/ACE/lib
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT foo=bar)
elseif (WIN32)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 file (TO_CMAKE_PATH "${tensorflow_LIB_DIR}" TENSORFLOW_LIB_PATH)
 file (TO_CMAKE_PATH "${tensorflow_cc_LIB_DIR}" TENSORFLOW_CC_LIB_PATH)
 file (TO_CMAKE_PATH "${wxWidgets_LIB_DIR}" WXWIDGETS_LIB_PATH)
 file (TO_CMAKE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-l -m 0 -t"
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${TENSORFLOW_LIB_PATH}
                                              ${TENSORFLOW_CC_LIB_PATH}
                                              ${WXWIDGETS_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT foo=bar)
endif ()

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -l -m 0 -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${TENSORFLOW_LIB_PATH};PATH=path_list_append:${TENSORFLOW_CC_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${TENSORFLOW_LIB_PATH};${TENSORFLOW_CC_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
