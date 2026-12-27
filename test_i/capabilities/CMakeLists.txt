if (UNIX)
 pkg_check_modules (PKG_CAP libcap)
 if (PKG_CAP_FOUND)
  set (CAP_SUPPORT TRUE)
  add_definitions (-DCAP_SUPPORT)
  set (CAP_INCLUDE_DIRS ${PKG_CAP_INCLUDE_DIRS})
  set (CAP_LIBRARIES ${PKG_CAP_LIBRARIES})
 endif (PKG_CAP_FOUND)
endif (UNIX)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############
if (UNIX)
 if (CAP_SUPPORT)
  include_directories (${CAP_INCLUDE_DIRS})
 endif (CAP_SUPPORT)
endif (UNIX)

include_directories (${ACE_INCLUDE_DIR})

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE capability_wrapper)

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

if (UNIX)
 if (CAP_SUPPORT)
  target_link_libraries (${EXECUTABLE} ${CAP_LIBRARIES})
 endif (CAP_SUPPORT)
endif (UNIX)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)

################ launchers ###############
if (UNIX)
 add_custom_command (TARGET ${EXECUTABLE} POST_BUILD
                     COMMAND chmod u+s $<TARGET_FILE:${EXECUTABLE}>
                     COMMENT "setting SUID bit on ${EXECUTABLE}")

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "12 /bin/bash"
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${PROJECT_SOURCE_DIR}/modules/ACE/lib
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/capabilities
                         ENVIRONMENT foo=bar)

################ tests ###################
 add_test (NAME setup_suid
           COMMAND sudo sh -c "chown root:root $<TARGET_FILE:${EXECUTABLE}> && chmod 4755 $<TARGET_FILE:${EXECUTABLE}>")
 add_test (NAME ${EXECUTABLE}_test
           COMMAND ${COMMAND} 12 /bin/bash
           WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/capabilities)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       LABELS wrapper)
 add_test (NAME cleanup_suid
           COMMAND sudo chown $ENV{USER}:$ENV{USER} $<TARGET_FILE:${EXECUTABLE}>)
 set_tests_properties (setup_suid PROPERTIES FIXTURES_SETUP SuidFixture)
 set_tests_properties (${EXECUTABLE}_test PROPERTIES FIXTURES_REQUIRED SuidFixture)
 set_tests_properties (cleanup_suid PROPERTIES FIXTURES_CLEANUP SuidFixture)
endif (UNIX)
