if (UNIX)
 pkg_check_modules (PKG_CAP libcap)
 if (PKG_CAP_FOUND)
  set (CAP_SUPPORT TRUE)
  add_definitions (-DCAP_SUPPORT)
  include_directories (${PKG_CAP_INCLUDE_DIRS})
 endif (PKG_CAP_FOUND)
endif (UNIX)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

#if (WIN32)
# include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
#endif (WIN32)

############## next target ################
set (EXECUTABLE debug_wrapper)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_u.cpp)

#if (WIN32)
# if (MSVC AND (NOT MSVC_VERSION LESS 1700))
#  generate_product_version (VERSION_FILES
#                            NAME ${EXECUTABLE}
#                            BUNDLE ${PROJECT_NAME}
##                          ICON "${CMAKE_SOURCE_DIR}/product.ico"
#                            ICON "${PROJECT_SOURCE_DIR}/share/Common_icon.ico"
#                            VERSION_MAJOR ${VERSION_MAJOR}
#                            VERSION_MINOR ${VERSION_MINOR}
#                            VERSION_PATCH ${VERSION_MICRO}
##                           VERSION_REVISION ${VERSION_DEVEL}
#                            VERSION_REVISION 0
#                            COMPANY_NAME ""
##                           COMPANY_COPYRIGHT "${COMPANY_NAME} (C) Copyright ${CURRENT_YEAR}"
#                            COMPANY_COPYRIGHT ""
#                            COMMENTS ${PACKAGE_DESCRIPTION_SUMMARY}
#                            ORIGINAL_FILENAME ""
#                            INTERNAL_NAME ""
#                            FILE_DESCRIPTION ${PACKAGE_DESCRIPTION})
#  set (${EXECUTABLE}_EXE_SRCS
#       ${${EXECUTABLE}_EXE_SRCS}
#       ${VERSION_FILES})
# endif (MSVC AND (NOT MSVC_VERSION LESS 1700))
#endif (WIN32)

add_executable (${EXECUTABLE}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE} PROPERTY FOLDER "test_u")

target_sources (${EXECUTABLE}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE}_EXE_SRCS})

#add_dependencies (${EXECUTABLE} ACE)

add_dependencies (${EXECUTABLE} Common)
add_dependencies (${EXECUTABLE} CommonLog)
add_dependencies (${EXECUTABLE} CommonTimer)

if (UNIX)
 if (CAP_SUPPORT)
  target_link_libraries (${EXECUTABLE} PUBLIC ${PKG_CAP_LIBRARIES})
 endif (CAP_SUPPORT)
endif (UNIX)

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_u)

if (UNIX)
 add_custom_command (TARGET ${EXECUTABLE} POST_BUILD
                     COMMAND chmod u+s $<TARGET_FILE:${EXECUTABLE}>
                     COMMENT "setting SUID bit on ${EXECUTABLE}")

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-l -t -f ${COMMAND}"
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${PROJECT_SOURCE_DIR}/modules/ACE/lib
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_u/debug
                         ENVIRONMENT foo=bar)

 add_test (NAME setup_suid
           COMMAND sudo sh -c "chown root:root $<TARGET_FILE:${EXECUTABLE}> && chmod 4755 $<TARGET_FILE:${EXECUTABLE}>")
 add_test (NAME ${EXECUTABLE}_test
           COMMAND ${COMMAND} -l -s -t -f ${COMMAND}
           WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_u/debug)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       LABELS wrapper)
 add_test (NAME cleanup_suid
           COMMAND sudo chown $ENV{USER}:$ENV{USER} $<TARGET_FILE:${EXECUTABLE}>)
 set_tests_properties (setup_suid PROPERTIES FIXTURES_SETUP SuidFixture)
 set_tests_properties (${EXECUTABLE}_test PROPERTIES FIXTURES_REQUIRED SuidFixture)
 set_tests_properties (cleanup_suid PROPERTIES FIXTURES_CLEANUP SuidFixture)
endif (UNIX)
