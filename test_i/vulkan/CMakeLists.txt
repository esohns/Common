if (UNIX)
 include (OS) # *TODO*: why is this needed ?
endif (UNIX)

set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/gl/scripts")
include (vulkan)
include (glfw)
include (glm)
#include (assimp)
include (tinyobjectloader)

set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../src/image/scripts")
include (stb)

############## includes ###############
if (VULKAN_SUPPORT)
 include_directories (${VULKAN_INCLUDE_DIRS})
endif (VULKAN_SUPPORT)
if (GLFW_SUPPORT)
 include_directories (${GLFW_INCLUDE_DIRS})
endif (GLFW_SUPPORT)
if (GLM_SUPPORT)
 include_directories (${GLM_INCLUDE_DIRS})
endif (GLM_SUPPORT)
if (TINY_OBJ_LOADER_SUPPORT)
 include_directories (${TINY_OBJ_LOADER_INCLUDE_DIRS})
endif (TINY_OBJ_LOADER_SUPPORT)
if (STB_IMAGE_SUPPORT)
 include_directories (${STB_IMAGE_INCLUDE_DIRS})
endif (STB_IMAGE_SUPPORT)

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
set (EXECUTABLE vulkan)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i.cpp
     test_i_app.cpp
     test_i_app.h
     test_i_vulkan_common.h
     test_i_vulkan_defines.h)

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

if (WIN32)
 target_link_libraries (${EXECUTABLE} PUBLIC winmm.lib)
endif (WIN32)
if (VULKAN_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${VULKAN_LIBRARIES})
endif (VULKAN_SUPPORT)
if (GLFW_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${GLFW_LIBRARIES})
endif (GLFW_SUPPORT)

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)

target_link_libraries (${EXECUTABLE} PUBLIC Common_Test_I)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

############### installation #############
install (TARGETS ${EXECUTABLE}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
if (WIN32)
 if (DEFINED ENV{LIB_ROOT})
  file (TO_NATIVE_PATH $ENV{LIB_ROOT} LIB_ROOT)
  string (REPLACE "\\" "\\\\" LIB_ROOT ${LIB_ROOT})
 endif (DEFINED ENV{LIB_ROOT})
 install (FILES ${LIB_ROOT}/glfw/lib-vc2022/glfw3.dll
          DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
endif (WIN32)
install (FILES etc/frag.spv etc/vert.spv
         DESTINATION "etc/${EXECUTABLE}" COMPONENT config)
install (FILES share/viking_room.obj share/viking_room.png share/vulkan_logo.png
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)

################ launchers ###############

set (ARGS_ "-l -t")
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
 file (TO_NATIVE_PATH "${GLFW_LIB_DIR}" GLFW_LIB_PATH)
 string (REPLACE "\\" "\\\\" GLFW_LIB_PATH ${GLFW_LIB_PATH})
 file (TO_NATIVE_PATH "${PNG_LIB_DIR}" PNG_LIB_PATH)
 string (REPLACE "\\" "\\\\" PNG_LIB_PATH ${PNG_LIB_PATH})
 file (TO_NATIVE_PATH "${ASSIMP_LIB_DIR}" ASSIMP_LIB_PATH)
 string (REPLACE "\\" "\\\\" ASSIMP_LIB_PATH ${ASSIMP_LIB_PATH})
 file (TO_NATIVE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 string (REPLACE "\\" "\\\\" ACE_LIB_PATH ${ACE_LIB_PATH})
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS ${ARGS_}
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GLFW_LIB_PATH}
                                              ${PNG_LIB_PATH}
                                              ${ASSIMP_LIB_PATH}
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
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GLFW_LIB_PATH};PATH=path_list_append:${PNG_LIB_PATH};PATH=path_list_append:${ASSIMP_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GLFW_LIB_PATH};${PNG_LIB_PATH};${ASSIMP_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
