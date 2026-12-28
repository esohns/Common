get_filename_component (BUILD_PATH ${CMAKE_CURRENT_BINARY_DIR}/../.. REALPATH)
get_filename_component (BUILD_PATH_SUFFIX ${BUILD_PATH} NAME)

include_directories (${wxWidgets_INCLUDE_DIRS})

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/image)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui/wxwidgets)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../..)

############## next target ###############
set (EXECUTABLE wxwidgets)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i.cpp)

set (EXECUTABLE_2 wxwidgets_2)

set (${EXECUTABLE_2}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_2.cpp
     test_i_2.h)

set (EXECUTABLE_3 wxwidgets_3)

set (${EXECUTABLE_3}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_3.cpp
     test_i_3.h
     test_i_3_ui.cpp
     test_i_3_ui.h
     test_i_3_ui_base.cpp
     test_i_3_ui_base.h)

if (WIN32)
 add_executable (${EXECUTABLE} WIN32
                 EXCLUDE_FROM_ALL)
 add_executable (${EXECUTABLE_2} WIN32
                 EXCLUDE_FROM_ALL)
 add_executable (${EXECUTABLE_3}
                 EXCLUDE_FROM_ALL)
else ()
 add_executable (${EXECUTABLE}
                 EXCLUDE_FROM_ALL)
 add_executable (${EXECUTABLE_2}
                 EXCLUDE_FROM_ALL)
 add_executable (${EXECUTABLE_3}
                 EXCLUDE_FROM_ALL)
endif (WIN32)

set_property (TARGET ${EXECUTABLE} PROPERTY FOLDER "test_i")
set_property (TARGET ${EXECUTABLE_2} PROPERTY FOLDER "test_i")
set_property (TARGET ${EXECUTABLE_3} PROPERTY FOLDER "test_i")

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

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)
target_precompile_headers (${EXECUTABLE_2}
                           REUSE_FROM ${EXECUTABLE})
target_precompile_headers (${EXECUTABLE_3}
                           REUSE_FROM ${EXECUTABLE})

target_link_libraries (${EXECUTABLE} PUBLIC ${wxWidgets_LIBRARIES})
target_link_libraries (${EXECUTABLE_2} PUBLIC ${wxWidgets_LIBRARIES})
target_link_libraries (${EXECUTABLE_3} PUBLIC ${wxWidgets_LIBRARIES})

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})
target_link_libraries (${EXECUTABLE_2} PUBLIC ${ACE_LIBRARY})
target_link_libraries (${EXECUTABLE_3} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE_2} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE_3} PUBLIC CommonLog)

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE_2} PUBLIC Common)
target_link_libraries (${EXECUTABLE_3} PUBLIC Common)

target_link_libraries (${EXECUTABLE_3} PUBLIC CommonUI_wxWidgets)

target_link_libraries (${EXECUTABLE} PUBLIC Common_Test_I)
target_link_libraries (${EXECUTABLE_2} PUBLIC Common_Test_I)
target_link_libraries (${EXECUTABLE_3} PUBLIC Common_Test_I)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
if (WIN32)
 if (DEFINED ENV{LIB_ROOT})
  file (TO_NATIVE_PATH $ENV{LIB_ROOT} LIB_ROOT)
  string (REPLACE "\\" "\\\\" LIB_ROOT ${LIB_ROOT})
 endif (DEFINED ENV{LIB_ROOT})
 install (FILES ${LIB_ROOT}/wxWidgets/lib/vc_x64_dll/wxbase316_vc_x64_custom.dll
          DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
endif (WIN32)
install (TARGETS ${EXECUTABLE_2}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES etc/test_i_2.xrc
         DESTINATION "etc/${EXECUTABLE}" COMPONENT config)
install (TARGETS ${EXECUTABLE_3}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES etc/test_i_3.xrc
         DESTINATION "etc/${EXECUTABLE}" COMPONENT config)

################ launchers ###############
file (TO_CMAKE_PATH "${wxWidgets_LIB_DIR}" wxWidgets_LIB_DIR)
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_2}" COMMAND_2)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}//${EXECUTABLE_3}" COMMAND_3)
elseif (WIN32)
 file (TO_CMAKE_PATH ${ACE_LIB_DIR} ACE_LIB_PATH)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_2}.exe" COMMAND_2)
 string (REPLACE "\\" "\\\\" COMMAND_2 ${COMMAND_2})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_3}.exe" COMMAND_3)
 string (REPLACE "\\" "\\\\" COMMAND_3 ${COMMAND_3})
endif ()
create_target_launcher (${EXECUTABLE}
                        COMMAND ${COMMAND}
                        ARGS "-l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${wxWidgets_LIB_DIR}
                                             ${ACE_LIB_PATH}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

create_target_launcher (${EXECUTABLE_2}
                        COMMAND ${COMMAND_2}
#                        ARGS "-l -t"
#                        FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${wxWidgets_LIB_DIR}
                                             ${ACE_LIB_PATH}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

create_target_launcher (${EXECUTABLE_3}
                        COMMAND ${COMMAND_3}
                        ARGS "-l -t"
#                        FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${wxWidgets_LIB_DIR}
                                             ${ACE_LIB_PATH}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE})
set_tests_properties (${EXECUTABLE}_test
                      PROPERTIES
                      LABELS interactiveGUI)
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${wxWidgets_LIB_DIR};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${wxWidgets_LIB_DIR};${ACE_LIB_PATH};%PATH%")
endif (WIN32)

add_test (NAME ${EXECUTABLE_2}_test
          COMMAND ${COMMAND_2} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE})
set_tests_properties (${EXECUTABLE_2}_test
                      PROPERTIES
                      LABELS interactiveGUI)
if (WIN32)
 set_tests_properties (${EXECUTABLE_2}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${wxWidgets_LIB_DIR};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${wxWidgets_LIB_DIR};${ACE_LIB_PATH};%PATH%")
endif (WIN32)

add_test (NAME ${EXECUTABLE_3}_test
          COMMAND ${COMMAND_3} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE})
set_tests_properties (${EXECUTABLE_3}_test
                      PROPERTIES
                      LABELS interactiveGUI)
if (WIN32)
 set_tests_properties (${EXECUTABLE_3}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${wxWidgets_LIB_DIR};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${wxWidgets_LIB_DIR};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
