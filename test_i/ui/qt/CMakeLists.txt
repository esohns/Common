string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

# Find includes in corresponding build directories
set (CMAKE_INCLUDE_CURRENT_DIR ON)
# Instruct CMake to run moc automatically when needed
set (CMAKE_AUTOMOC ON)
# Create code from a list of Qt designer ui files
set (CMAKE_AUTOUIC ON)

include_directories (${ACE_INCLUDE_DIR})

include_directories (${QT_INCLUDE_DIRS})
if (WIN32)
 include_directories ("$ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64/include;$ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64/include/QtCore;$ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64/include/QtWidgets;$ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64/include/QtGui")

 set (AUTOGEN_BUILD_DIR ${CMAKE_CURRENT_BINARY_DIR})
 include_directories (${AUTOGEN_BUILD_DIR}/include_${CMAKE_BUILD_TYPE})

 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui/qt)
include_directories (${CMAKE_BINARY_DIR})

# Populate a CMake variable with the sources
set (EXECUTABLE qt)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     mainwindow.ui
     mainwindow.cpp
     mainwindow.h
     test_i.cpp)

add_executable (${EXECUTABLE}
                EXCLUDE_FROM_ALL)

set (EXECUTABLE_2 qt_2)

set (${EXECUTABLE_2}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     mainwindow.ui
     mainwindow.cpp
     mainwindow.h
     mainwindow_2.cpp
     mainwindow_2.h
     mainwindow_2.inl
     test_i_2.cpp)

add_executable (${EXECUTABLE_2}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE} PROPERTY FOLDER "test_i")
set_property (TARGET ${EXECUTABLE_2} PROPERTY FOLDER "test_i")

target_sources (${EXECUTABLE}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE}_EXE_SRCS})
target_sources (${EXECUTABLE_2}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_2}_EXE_SRCS})

#add_dependencies (${EXECUTABLE} ACE)

#add_dependencies (${EXECUTABLE} Common)
#add_dependencies (${EXECUTABLE} CommonLog)
#add_dependencies (${EXECUTABLE} CommonTimer)

#add_dependencies (${EXECUTABLE} Common_Test_I)

target_link_libraries (${EXECUTABLE} PUBLIC ${QT_LIBRARIES})

#add_dependencies (${EXECUTABLE_2} ACE)

#add_dependencies (${EXECUTABLE_2} Common)
#add_dependencies (${EXECUTABLE_2} CommonLog)
#add_dependencies (${EXECUTABLE_2} CommonTimer)
add_dependencies (${EXECUTABLE_2} CommonUI_Qt)

#add_dependencies (${EXECUTABLE_2} Common_Test_I)

if (UNIX)
 target_link_libraries (${EXECUTABLE_2} PUBLIC ${CMAKE_THREAD_LIBS_INIT})
endif (UNIX)

target_link_libraries (${EXECUTABLE_2} PUBLIC ${QT_LIBRARIES})

target_link_libraries (${EXECUTABLE_2} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_2} PUBLIC CommonUI_Qt)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PUBLIC stdafx.h)
target_precompile_headers (${EXECUTABLE_2}
                           REUSE_FROM ${EXECUTABLE})

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
if (WIN32)
 if (DEFINED ENV{LIB_ROOT})
  file (TO_NATIVE_PATH $ENV{LIB_ROOT} LIB_ROOT)
  string (REPLACE "\\" "\\\\" LIB_ROOT ${LIB_ROOT})
 endif (DEFINED ENV{LIB_ROOT})
 install (FILES ${LIB_ROOT}/qt/5.15.2/msvc2019_64/bin/Qt5Core.dll
                ${LIB_ROOT}/qt/5.15.2/msvc2019_64/bin/Qt5Gui.dll
                ${LIB_ROOT}/qt/5.15.2/msvc2019_64/bin/Qt5Widgets.dll
          DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
 install (FILES ${LIB_ROOT}/qt/5.15.2/msvc2019_64/plugins/platforms/qwindows.dll
          DESTINATION ${INSTALL_BIN_DIR}/platforms COMPONENT test_i)
endif (WIN32)
install (TARGETS ${EXECUTABLE_2}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)

################ launchers ###############
file (TO_CMAKE_PATH "${QT5_LIB_DIR}" QT_LIB_DIR)
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_2}" COMMAND_2)
elseif (WIN32)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_2}.exe" COMMAND_2)
 string (REPLACE "\\" "\\\\" COMMAND_2 ${COMMAND_2})
 file (TO_CMAKE_PATH ${ACE_LIB_DIR} ACE_LIB_PATH)
endif ()
create_target_launcher (${EXECUTABLE}
                        COMMAND ${COMMAND}
                        ARGS "-l -t"
#                         FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${QT_LIB_DIR}
                                             ${ACE_LIB_PATH}
                        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                        ENVIRONMENT foo=bar)

create_target_launcher (${EXECUTABLE_2}
                        COMMAND ${COMMAND_2}
                        ARGS "-l -t"
#                        FORWARD_ARGS
                        RUNTIME_LIBRARY_DIRS ${QT_LIB_DIR}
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
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${QT_LIB_DIR};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${QT_LIB_DIR};${ACE_LIB_PATH};%PATH%")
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
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${QT_LIB_DIR};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${QT_LIB_DIR};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
