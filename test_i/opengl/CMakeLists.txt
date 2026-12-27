set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/gl/scripts")
include (OpenGL)
include (glut)
include (glew)
include (glm)
include (assimp)
set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/image/scripts")
include (png)

include (ffmpeg)

############## includes ###############
if (GLUT_SUPPORT)
 include_directories (${GLUT_INCLUDE_DIRS})
endif (GLUT_SUPPORT)

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/gl)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/image)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../src/log)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/..)

############## next target ###############
set (EXECUTABLE opengl)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i.cpp
     test_i_opengl_common.h
     test_i_opengl_defines.h)
if (GLUT_SUPPORT)
set (${EXECUTABLE}_EXE_SRCS
     ${${EXECUTABLE}_EXE_SRCS}
     test_i_glut_callbacks.cpp
     test_i_glut_callbacks.h)
endif (GLUT_SUPPORT)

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
if (OPENGL_SUPPORT)
 add_dependencies (${EXECUTABLE} CommonOpenGL)
endif (OPENGL_SUPPORT)
add_dependencies (${EXECUTABLE} CommonTimer)

add_dependencies (${EXECUTABLE} Common_Test_I)

if (OPENGL_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${OPENGL_LIBRARIES})
endif (OPENGL_SUPPORT)
if (GLUT_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${GLUT_LIBRARIES})
endif (GLUT_SUPPORT)
if (GLEW_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${GLEW_LIBRARIES})
endif (GLEW_SUPPORT)

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
if (OPENGL_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC CommonOpenGL)
endif (OPENGL_SUPPORT)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)

target_link_libraries (${EXECUTABLE} PUBLIC Common_Test_I)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
install (FILES etc/fragment_shader.glsl etc/vertex_shader.glsl
         DESTINATION "etc/${EXECUTABLE}" COMPONENT config)
install (FILES share/opengl_logo.png
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)

################ launchers ###############

set (ARGS_ "-l -t")
set (ENVIRONMENT "GLUT_FPS=1000")
if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS ${ARGS_}
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})
elseif (WIN32)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
# file (TO_NATIVE_PATH "${LIBNOISE_LIB_DIR}" LIBNOISE_LIB_PATH)
# string (REPLACE "\\" "\\\\" LIBNOISE_LIB_PATH ${LIBNOISE_LIB_PATH})
 file (TO_NATIVE_PATH "${GLEW_LIB_DIR}" GLEW_LIB_PATH)
 string (REPLACE "\\" "\\\\" GLEW_LIB_PATH ${GLEW_LIB_PATH})
# file (TO_NATIVE_PATH "${GLUT_LIB_DIR}" GLUT_LIB_PATH)
# string (REPLACE "\\" "\\\\" GLUT_LIB_PATH ${GLUT_LIB_PATH})
 file (TO_NATIVE_PATH "${PNG_LIB_DIR}" PNG_LIB_PATH)
 string (REPLACE "\\" "\\\\" PNG_LIB_PATH ${PNG_LIB_PATH})
 file (TO_NATIVE_PATH "${ASSIMP_LIB_DIR}" ASSIMP_LIB_PATH)
 string (REPLACE "\\" "\\\\" ASSIMP_LIB_PATH ${ASSIMP_LIB_PATH})
 # *NOTE*: ffmpeg was built with "vcpkg-libpng" support, so now there is a new dependency to zlib1.dll, liblzma.dll, iconv-2.dll :-(
 file (TO_NATIVE_PATH "${VCPKG_BIN_DIR}" VCPKG_LIB_PATH)
 string (REPLACE "\\" "\\\\" VCPKG_LIB_PATH ${VCPKG_LIB_PATH})
 file (TO_NATIVE_PATH "${ffmpeg_LIB_DIR}" FFMPEG_LIB_PATH)
 string (REPLACE "\\" "\\\\" FFMPEG_LIB_PATH ${FFMPEG_LIB_PATH})
 file (TO_NATIVE_PATH "${ImageMagick_LIB_DIR}" IMAGEMAGICK_LIB_PATH)
 string (REPLACE "\\" "\\\\" IMAGEMAGICK_LIB_PATH ${IMAGEMAGICK_LIB_PATH})
 file (TO_NATIVE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 string (REPLACE "\\" "\\\\" ACE_LIB_PATH ${ACE_LIB_PATH})
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS ${ARGS_}
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GLEW_LIB_PATH}
#                                              ${GLUT_LIB_PATH}
                                              ${PNG_LIB_PATH}
                                              ${ASSIMP_LIB_PATH}
#                                              ${LIBNOISE_LIB_PATH}
                                              ${VCPKG_LIB_PATH}
                                              ${FFMPEG_LIB_PATH}
                                              ${IMAGEMAGICK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})
endif ()

################ tests ###################
add_test (NAME ${EXECUTABLE}_test
          COMMAND ${COMMAND} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/${EXECUTABLE})
set_tests_properties (${EXECUTABLE}_test
                      PROPERTIES
                      LABELS interactive3D)
if (WIN32)
 set_tests_properties (${EXECUTABLE}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GLEW_LIB_PATH};PATH=path_list_append:${GLUT_LIB_PATH};PATH=path_list_append:${PNG_LIB_PATH};PATH=path_list_append:${ASSIMP_LIB_PATH};PATH=path_list_append:${VCPKG_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GLEW_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
