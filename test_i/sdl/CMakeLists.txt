set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/math/scripts")
include (fftw)

string (REPLACE ${CMAKE_SOURCE_DIR} "" BUILD_PATH_SUFFIX ${CMAKE_BINARY_DIR})
string (SUBSTRING ${BUILD_PATH_SUFFIX} 1 -1 BUILD_PATH_SUFFIX)

############## definitions ###############

############## includes ###############
if (FFTW_SUPPORT)
 include_directories (${FFTW_INCLUDE_DIRS})
endif (FFTW_SUPPORT)

include_directories (${SDL_INCLUDE_DIRS})

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/sdl)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/timer)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE sdl)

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

if (FFTW_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${FFTW_LIBRARIES})
endif (FFTW_SUPPORT)

target_link_libraries (${EXECUTABLE} PUBLIC ${SDL_LIBRARIES})

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE} PUBLIC CommonSDL)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PUBLIC stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)

################ launchers ###############
#set (ENVIRONMENT_SDL "")
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 if (SDL_USE)
  set (COMMAND "arecord -f S16_LE -c 1 -r 44100 -t raw | ${COMMAND} -i")
 endif (SDL_USE)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-l -t -w"
#                          FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${RUNTIME_LIBRARY_DIRS}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT_SDL})
elseif (WIN32)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 if (FFTW_SUPPORT)
  file (TO_NATIVE_PATH "${FFTW_LIB_DIR}" FFTW_LIB_PATH)
  string (REPLACE "\\" "\\\\" FFTW_LIB_PATH ${FFTW_LIB_PATH})
 endif (FFTW_SUPPORT)
 set (NATIVE_PATHS "")
 foreach (dir IN LISTS SDL_LIB_DIR)
  file (TO_NATIVE_PATH "${dir}" native_dir)
  string (REPLACE "\\" "\\\\" native_dir ${native_dir})
  list (APPEND NATIVE_PATHS "${native_dir}")
 endforeach ()
 list (JOIN NATIVE_PATHS ";" SDL_LIB_PATH)
 file (TO_NATIVE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 string (REPLACE "\\" "\\\\" ACE_LIB_PATH ${ACE_LIB_PATH})
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS "-l -t -w"
#                          FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${FFTW_LIB_PATH}
                                              ${SDL_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT_SDL})
endif ()

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -l -t -w
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${FFTW_LIB_PATH};PATH=path_list_append:${SDL_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${FFTW_LIB_PATH};PATH=${SDL_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
