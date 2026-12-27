if (UNIX)
 pkg_check_modules (PKG_CAIRO cairo)
 if (PKG_CAIRO_FOUND)
  add_definitions (-DCAIRO_SUPPORT)
 endif (PKG_CAIRO_FOUND)
 pkg_check_modules (PKG_CUPS cups)
 if (PKG_CUPS_FOUND)
  set (CUPS_LIBRARY ${PKG_CUPS_LIBRARIES})
  add_definitions (-DCUPS_SUPPORT)
 else ()
  set (CUPS_LIB_FILE cups)
  find_library (CUPS_LIBRARY
                NAMES ${CUPS_LIB_FILE} libcups.so libcups.so.2
                PATHS /usr/lib /usr
                PATH_SUFFIXES x86_64-linux-gnu lib64
                DOC "searching for ${CUPS_LIB_FILE} (system paths)")
  if (NOT CUPS_LIBRARY)
   message (WARNING "could not find ${CUPS_LIB_FILE} (was: \"${CUPS_LIBRARY}\")")
  else ()
   add_definitions (-DCUPS_SUPPORT)
  endif (NOT CUPS_LIBRARY)
 endif (PKG_CUPS_FOUND)
elseif (WIN32)
 if (GTK3_SUPPORT)
  add_definitions (-DCAIRO_SUPPORT)
 endif (GTK3_SUPPORT)
endif ()

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############
if (UNIX)
 include_directories (${PKG_CAIRO_INCLUDE_DIRS})
 include_directories (${PKG_CUPS_INCLUDE_DIRS})
elseif (WIN32)
 if (GTK3_SUPPORT)
  include_directories (${GTK3_INCLUDE_DIRS})
 endif (GTK3_SUPPORT)
endif ()

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../3rd_party)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/parser)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE print)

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
#add_dependencies (${EXECUTABLE} CommonParser)
add_dependencies (${EXECUTABLE} CommonTimer)

#add_dependencies (${EXECUTABLE} Common_Test_I)

if (UNIX)
 target_link_libraries (${EXECUTABLE} ${PKG_CAIRO_LIBRARIES})
 target_link_libraries (${EXECUTABLE} ${CUPS_LIBRARY})
elseif (WIN32)
 if (GTK3_SUPPORT)
  target_link_libraries (${EXECUTABLE} ${GTK3_LIBRARIES})
 endif (GTK3_SUPPORT)
endif ()

target_link_libraries (${EXECUTABLE} ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} Common)
target_link_libraries (${EXECUTABLE} CommonLog)
#target_link_libraries (${EXECUTABLE} CommonParser)
target_link_libraries (${EXECUTABLE} CommonTimer)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)

################ launchers ###############
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
elseif (WIN32)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 file (TO_NATIVE_PATH ${ACE_LIB_DIR} ACE_LIB_PATH)
 string (REPLACE "\\" "\\\\" ACE_LIB_PATH ${ACE_LIB_PATH})
 if (GTK3_SUPPORT)
  file (TO_NATIVE_PATH ${GTK3_LIB_DIRS} GTK3_LIB_PATH)
  string (REPLACE "\\" "\\\\" GTK3_LIB_PATH ${GTK3_LIB_PATH})
 endif (GTK3_SUPPORT)
endif ()
set (ARGS_ [=[-l -s "Hello World" -t]=])
create_target_launcher (${EXECUTABLE}
                        COMMAND ${COMMAND}
                        ARGS ${ARGS_}
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${GTK3_LIB_PATH}
                                             ${ACE_LIB_PATH}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -l -s "Hello World" -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=PATH=path_list_append:${GTK3_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GTK3_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
