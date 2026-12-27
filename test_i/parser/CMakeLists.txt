if (UNIX)
 pkg_check_modules (PKG_FLEX_BISON QUIET flex bison)
endif (UNIX)

include (iconv)
set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/xml/scripts")
include (libxml2)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############
if (UNIX)
 include_directories (${PKG_FLEX_BISON_INCLUDE_DIRS})
endif (UNIX)
if (LIBXML2_SUPPORT)
 include_directories (${LIBXML2_INCLUDE_DIRS})
endif (LIBXML2_SUPPORT)

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../3rd_party/msvc)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/parser)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/parser/bencoding)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/parser/m3u)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE parser)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i.cpp)

set (EXECUTABLE_2 parser_2)

set (${EXECUTABLE_2}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_2.cpp)

set (EXECUTABLE_3 parser_3)

set (${EXECUTABLE_3}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_3.cpp)

set (EXECUTABLE_4 parser_4)

set (${EXECUTABLE_4}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_4.cpp)

add_executable (${EXECUTABLE}
                EXCLUDE_FROM_ALL)
add_executable (${EXECUTABLE_2}
                EXCLUDE_FROM_ALL)
add_executable (${EXECUTABLE_3}
                EXCLUDE_FROM_ALL)
add_executable (${EXECUTABLE_4}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE} PROPERTY FOLDER "test_i")
set_property (TARGET ${EXECUTABLE_2} PROPERTY FOLDER "test_i")
set_property (TARGET ${EXECUTABLE_3} PROPERTY FOLDER "test_i")
set_property (TARGET ${EXECUTABLE_4} PROPERTY FOLDER "test_i")

target_sources (${EXECUTABLE}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE}_EXE_SRCS})
target_sources (${EXECUTABLE_2}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_2}_EXE_SRCS})
target_sources (${EXECUTABLE_3}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_3}_EXE_SRCS})
target_sources (${EXECUTABLE_4}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_4}_EXE_SRCS})

#add_dependencies (${EXECUTABLE} ACE)

add_dependencies (${EXECUTABLE} Common)
add_dependencies (${EXECUTABLE} CommonLog)
add_dependencies (${EXECUTABLE} CommonParser)
add_dependencies (${EXECUTABLE} CommonParser_Bencoding)
add_dependencies (${EXECUTABLE} CommonTimer)

#add_dependencies (${EXECUTABLE} Common_Test_I)

target_link_libraries (${EXECUTABLE} ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} Common)
target_link_libraries (${EXECUTABLE} CommonLog)
target_link_libraries (${EXECUTABLE} CommonParser)
target_link_libraries (${EXECUTABLE} CommonParser_Bencoding)
target_link_libraries (${EXECUTABLE} CommonTimer)

#add_dependencies (${EXECUTABLE_2} ACE)

add_dependencies (${EXECUTABLE_2} Common)
add_dependencies (${EXECUTABLE_2} CommonLog)
add_dependencies (${EXECUTABLE_2} CommonParser)
add_dependencies (${EXECUTABLE_2} CommonParser_Bencoding)
add_dependencies (${EXECUTABLE_2} CommonTimer)

#add_dependencies (${EXECUTABLE_2} Common_Test_I)

target_link_libraries (${EXECUTABLE_2} ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_2} Common)
target_link_libraries (${EXECUTABLE_2} CommonLog)
target_link_libraries (${EXECUTABLE_2} CommonParser)
target_link_libraries (${EXECUTABLE_2} CommonParser_Bencoding)
target_link_libraries (${EXECUTABLE_2} CommonTimer)

#add_dependencies (${EXECUTABLE_3} ACE)

add_dependencies (${EXECUTABLE_3} Common)
add_dependencies (${EXECUTABLE_3} CommonLog)
add_dependencies (${EXECUTABLE_3} CommonParser)
add_dependencies (${EXECUTABLE_3} CommonParser_M3U)
add_dependencies (${EXECUTABLE_3} CommonTimer)

#add_dependencies (${EXECUTABLE_3} Common_Test_I)

target_link_libraries (${EXECUTABLE_3} ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_3} Common)
target_link_libraries (${EXECUTABLE_3} CommonLog)
target_link_libraries (${EXECUTABLE_3} CommonParser)
target_link_libraries (${EXECUTABLE_3} CommonParser_M3U)
target_link_libraries (${EXECUTABLE_3} CommonTimer)

#add_dependencies (${EXECUTABLE_4} ACE)

add_dependencies (${EXECUTABLE_4} Common)
add_dependencies (${EXECUTABLE_4} CommonLog)
add_dependencies (${EXECUTABLE_4} CommonTimer)

#add_dependencies (${EXECUTABLE_4} Common_Test_I)

if (LIBXML2_SUPPORT)
 target_link_libraries (${EXECUTABLE_4} "${LIBXML2_LIBRARIES}")
endif (LIBXML2_SUPPORT)

target_link_libraries (${EXECUTABLE_4} ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_4} Common)
target_link_libraries (${EXECUTABLE_4} CommonLog)
target_link_libraries (${EXECUTABLE_4} CommonTimer)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)
target_precompile_headers (${EXECUTABLE_2}
                           REUSE_FROM ${EXECUTABLE})
target_precompile_headers (${EXECUTABLE_3}
                           REUSE_FROM ${EXECUTABLE})
target_precompile_headers (${EXECUTABLE_4}
                           REUSE_FROM ${EXECUTABLE})

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES share/test.txt
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)
install (TARGETS ${EXECUTABLE_2}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES share/test_2.txt share/test_2_2.txt
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)
install (TARGETS ${EXECUTABLE_3}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES share/test_3.m3u
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)
install (TARGETS ${EXECUTABLE_4}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
if (WIN32)
 if (DEFINED ENV{LIB_ROOT})
  file (TO_NATIVE_PATH $ENV{LIB_ROOT} LIB_ROOT)
  string (REPLACE "\\" "\\\\" LIB_ROOT ${LIB_ROOT})
 endif (DEFINED ENV{LIB_ROOT})
 if (IS_DEBUG)
  set (LIB_FILE_SUFFIX_2 "D")
 else ()
  set (LIB_FILE_SUFFIX_2 "")
 endif (IS_DEBUG)
 install (FILES ${LIB_ROOT}/libiconv/output/x64/${CMAKE_BUILD_TYPE}/libiconv${LIB_FILE_SUFFIX_2}.dll
                ${LIB_ROOT}/libxml2/build/msvc/${CMAKE_BUILD_TYPE}/libxml2${LIB_FILE_SUFFIX}.dll
          DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
endif (WIN32)
install (FILES share/test_4.xml
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)

################ launchers ###############
set (ARG_FILE "share/test.txt")
set (ARG_FILE_2 "share/test_2.txt")
set (ARG_FILE_3 "share/test_3.m3u")
set (ARG_FILE_4 "share/test_4.xml")
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_2}" COMMAND_2)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_3}" COMMAND_3)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_4}" COMMAND_4)
elseif (WIN32)
 file (TO_NATIVE_PATH "${ARG_FILE}" ARG_FILE)
 string (REPLACE "\\" "\\\\" ARG_FILE ${ARG_FILE})
 file (TO_NATIVE_PATH "${ARG_FILE_2}" ARG_FILE_2)
 string (REPLACE "\\" "\\\\" ARG_FILE_2 ${ARG_FILE_2})
 file (TO_NATIVE_PATH "${ARG_FILE_3}" ARG_FILE_3)
 string (REPLACE "\\" "\\\\" ARG_FILE_3 ${ARG_FILE_3})
 file (TO_NATIVE_PATH "${ARG_FILE_4}" ARG_FILE_4)
 string (REPLACE "\\" "\\\\" ARG_FILE_4 ${ARG_FILE_4})
 file (TO_NATIVE_PATH "${LIBICONV_LIB_DIR}" LIBICONV_LIB_PATH)
 string (REPLACE "\\" "\\\\" LIBICONV_LIB_PATH ${LIBICONV_LIB_PATH})
 file (TO_NATIVE_PATH "${LIBXML2_LIB_DIR}" LIBXML2_LIB_PATH)
 string (REPLACE "\\" "\\\\" LIBXML2_LIB_PATH ${LIBXML2_LIB_PATH})
# if (GTK_SUPPORT)
#  file (TO_NATIVE_PATH "${GTK_LIB_DIRS}" GTK_LIB_PATH)
#  string (REPLACE "\\" "\\\\" GTK_LIB_PATH ${GTK_LIB_PATH})
# endif (GTK_SUPPORT)
 file (TO_NATIVE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 string (REPLACE "\\" "\\\\" ACE_LIB_PATH ${ACE_LIB_PATH})
 set (RUNTIME_LIBRARY_DIRS ${LIBICONV_LIB_PATH}
                           ${LIBXML2_LIB_PATH}
                           ${ACE_LIB_PATH})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_2}.exe" COMMAND_2)
 string (REPLACE "\\" "\\\\" COMMAND_2 ${COMMAND_2})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_3}.exe" COMMAND_3)
 string (REPLACE "\\" "\\\\" COMMAND_3 ${COMMAND_3})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_4}.exe" COMMAND_4)
 string (REPLACE "\\" "\\\\" COMMAND_4 ${COMMAND_4})
endif ()
create_target_launcher (${EXECUTABLE}
                        COMMAND ${COMMAND}
                        ARGS "-f ${ARG_FILE} -l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${RUNTIME_LIBRARY_DIRS}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                        ENVIRONMENT foo=bar)
create_target_launcher (${EXECUTABLE_2}
                        COMMAND ${COMMAND_2}
                        ARGS "-f ${ARG_FILE_2} -l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${RUNTIME_LIBRARY_DIRS}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                        ENVIRONMENT foo=bar)
create_target_launcher (${EXECUTABLE_3}
                        COMMAND ${COMMAND_3}
                        ARGS "-f ${ARG_FILE_3} -l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${RUNTIME_LIBRARY_DIRS}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                        ENVIRONMENT foo=bar)
create_target_launcher (${EXECUTABLE_4}
                        COMMAND ${COMMAND_4}
                        ARGS "-f ${ARG_FILE_4} -l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${RUNTIME_LIBRARY_DIRS}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -f ${ARG_FILE} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${LIBICONV_LIB_PATH};PATH=path_list_append:${LIBXML2_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${LIBICONV_LIB_PATH};PATH=${LIBXML2_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)

add_test (NAME ${EXECUTABLE_2}_test
          COMMAND ${COMMAND_2} -f ${ARG_FILE_2} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE_2}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${LIBICONV_LIB_PATH};PATH=path_list_append:${LIBXML2_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${LIBICONV_LIB_PATH};PATH=${LIBXML2_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)

add_test (NAME ${EXECUTABLE_3}_test
          COMMAND ${COMMAND_3} -f ${ARG_FILE_3} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE_3}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${LIBICONV_LIB_PATH};PATH=path_list_append:${LIBXML2_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${LIBICONV_LIB_PATH};PATH=${LIBXML2_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)

add_test (NAME ${EXECUTABLE_4}_test
          COMMAND ${COMMAND_4} -f ${ARG_FILE_4} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE_4}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${LIBICONV_LIB_PATH};PATH=path_list_append:${LIBXML2_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${LIBICONV_LIB_PATH};PATH=${LIBXML2_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
