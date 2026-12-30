set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/image/scripts")
include (png)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############
if (TESSERACT_SUPPORT)
 include_directories (${TESSERACT_INCLUDE_DIRS})
endif (TESSERACT_SUPPORT)

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE ocr)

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

############## definitions ###############

############## libraries ###############

#add_dependencies (${EXECUTABLE} ACE)

add_dependencies (${EXECUTABLE} Common)
add_dependencies (${EXECUTABLE} CommonLog)
add_dependencies (${EXECUTABLE} CommonSDL)
add_dependencies (${EXECUTABLE} CommonTimer)

#add_dependencies (${EXECUTABLE} Common_Test_I)

target_link_libraries (${EXECUTABLE} PUBLIC ${CMAKE_THREAD_LIBS_INIT})

if (TESSERACT_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${TESSERACT_LIBRARIES})
endif (TESSERACT_SUPPORT)

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PUBLIC stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES share/eurotext.png
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)

################ launchers ###############
file (TO_NATIVE_PATH "$ENV{LIB_ROOT}/tesseract/traineddata" TESSDATA_PREFIX)
if (UNIX)
 set (ENVIRONMENT_TESSERACT "TESSDATA_PREFIX=${TESSDATA_PREFIX}")
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-f share/eurotext.png -l -t"
#                          FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${RUNTIME_LIBRARY_DIRS}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT_TESSERACT})
elseif (WIN32)
 string (REPLACE "\\" "\\\\" TESSDATA_PREFIX ${TESSDATA_PREFIX})
 set (ENVIRONMENT_TESSERACT "TESSDATA_PREFIX=${TESSDATA_PREFIX}")
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 set (NATIVE_PATHS "")
 foreach (dir IN LISTS PNG_LIB_DIR)
  file (TO_NATIVE_PATH "${dir}" native_dir)
  string (REPLACE "\\" "\\\\" native_dir ${native_dir})
  list (APPEND NATIVE_PATHS "${native_dir}")
 endforeach ()
 list (JOIN NATIVE_PATHS ";" PNG_LIB_PATH)
 if (TESSERACT_SUPPORT)
  set (NATIVE_PATHS "")
  foreach (dir IN LISTS TESSERACT_LIB_DIR)
   file (TO_NATIVE_PATH "${dir}" native_dir)
   string (REPLACE "\\" "\\\\" native_dir ${native_dir})
   list (APPEND NATIVE_PATHS "${native_dir}")
  endforeach ()
  list (JOIN NATIVE_PATHS ";" TESSERACT_LIB_PATH)
 endif (TESSERACT_SUPPORT)
 file (TO_NATIVE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 string (REPLACE "\\" "\\\\" ACE_LIB_PATH ${ACE_LIB_PATH})
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-f share\\\\eurotext.png -l -t"
#                          FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${PNG_LIB_PATH}
                                              ${TESSERACT_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT_TESSERACT})
endif ()

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -f share/eurotext.png -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${PNG_LIB_PATH};PATH=path_list_append:${TESSERACT_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${PNG_LIB_PATH};PATH=${TESSERACT_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
