if (GTKGL_SUPPORT)
 set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../../src/gl/scripts")
 include (OpenGL)
 include (glut)
 include (glew)
 include (glm)
 include (assimp)

 set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../../src/image/scripts")
 include (png)
endif (GTKGL_SUPPORT)

include (ffmpeg)

set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui/scripts")
include (cef)
include (webkit)

############## includes ###############
if (GLUT_SUPPORT)
 include_directories (${GLUT_INCLUDE_DIRS})
endif (GLUT_SUPPORT)

include_directories (${GTK_INCLUDE_DIRS})

if (CEF_SUPPORT)
 set (CMAKE_CXX_STANDARD 20)
 set (CMAKE_CXX_STANDARD_REQUIRED YES)

 include_directories (${CEF_INCLUDE_DIRS})
endif (CEF_SUPPORT)
if (WEBKIT_SUPPORT)
 include_directories (${WEBKIT_INCLUDE_DIRS})
endif (WEBKIT_SUPPORT)

include_directories (${CMAKE_CURRENT_BINARY_DIR}/../../..)
if (WIN32)
 include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../include)
endif (WIN32)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/gl)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/image)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/log)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/timer)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui)
include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../../../src/ui/gtk)

include_directories (${CMAKE_CURRENT_SOURCE_DIR}/../..)

############## next target ###############
set (EXECUTABLE gtk)

set (${EXECUTABLE}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i.cpp
     test_i_gtk_defines.h)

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
if (GTKGL_SUPPORT)
 add_dependencies (${EXECUTABLE} CommonOpenGL)
endif (GTKGL_SUPPORT)
add_dependencies (${EXECUTABLE} CommonTimer)
add_dependencies (${EXECUTABLE} CommonUI)
add_dependencies (${EXECUTABLE} CommonUI_GTK)

#add_dependencies (${EXECUTABLE} Common_Test_I)

if (UNIX)
 if (CMAKE_COMPILER_IS_GNUCXX)
  target_link_options (${EXECUTABLE} PUBLIC "-rdynamic")
 else ()
  target_link_options (${EXECUTABLE} PUBLIC "-Wl,--export-dynamic")
 endif (CMAKE_COMPILER_IS_GNUCXX)
endif (UNIX)

if (GTKGL_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC ${OPENGL_LIBRARIES})
 if (GLUT_SUPPORT)
  target_link_libraries (${EXECUTABLE} PUBLIC ${GLUT_LIBRARIES})
 endif (GLUT_SUPPORT)
 if (GLEW_SUPPORT)
  target_link_libraries (${EXECUTABLE} PUBLIC ${GLEW_LIBRARIES})
 endif (GLEW_SUPPORT)
endif (GTKGL_SUPPORT)
target_link_libraries (${EXECUTABLE} PUBLIC ${GTK_LIBRARIES})

target_link_libraries (${EXECUTABLE} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE} PUBLIC Common)
target_link_libraries (${EXECUTABLE} PUBLIC CommonLog)
if (GTKGL_SUPPORT)
 target_link_libraries (${EXECUTABLE} PUBLIC CommonOpenGL)
endif (GTKGL_SUPPORT)
target_link_libraries (${EXECUTABLE} PUBLIC CommonTimer)
target_link_libraries (${EXECUTABLE} PUBLIC CommonUI)
target_link_libraries (${EXECUTABLE} PUBLIC CommonUI_GTK)

target_link_libraries (${EXECUTABLE} PUBLIC Common_Test_I)

# add PCH
target_precompile_headers (${EXECUTABLE}
                           PRIVATE stdafx.h)

############## next target ###############
set (EXECUTABLE_2 gtk_2)

set (${EXECUTABLE_2}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_2.cpp
     test_i_gtk_callbacks.cpp
     test_i_gtk_callbacks.h
     test_i_gtk_defines.h)

add_executable (${EXECUTABLE_2}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE_2} PROPERTY FOLDER "test_i")

target_sources (${EXECUTABLE_2}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_2}_EXE_SRCS})

#add_dependencies (${EXECUTABLE_2} ACE)

add_dependencies (${EXECUTABLE_2} Common)
add_dependencies (${EXECUTABLE_2} CommonLog)
if (GTKGL_SUPPORT)
 add_dependencies (${EXECUTABLE_2} CommonOpenGL)
endif (GTKGL_SUPPORT)
add_dependencies (${EXECUTABLE_2} CommonTimer)
add_dependencies (${EXECUTABLE_2} CommonUI)
add_dependencies (${EXECUTABLE_2} CommonUI_GTK)

#add_dependencies (${EXECUTABLE_2} Common_Test_I)

if (UNIX)
 if (CMAKE_COMPILER_IS_GNUCXX)
  target_link_options (${EXECUTABLE_2} PUBLIC "-rdynamic")
 else ()
  target_link_options (${EXECUTABLE_2} PUBLIC "-Wl,--export-dynamic")
 endif (CMAKE_COMPILER_IS_GNUCXX)
endif (UNIX)

if (UNIX)
 target_link_libraries (${EXECUTABLE_2} PUBLIC X11)
 target_link_libraries (${EXECUTABLE_2} PUBLIC GL)
elseif (WIN32)
 target_link_libraries (${EXECUTABLE_2} PUBLIC OpenGL32)
endif (UNIX)
target_link_libraries (${EXECUTABLE_2} PUBLIC ${GTK_LIBRARIES})

target_link_libraries (${EXECUTABLE_2} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_2} PUBLIC Common)
target_link_libraries (${EXECUTABLE_2} PUBLIC CommonOpenGL)
target_link_libraries (${EXECUTABLE_2} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE_2} PUBLIC CommonTimer)
target_link_libraries (${EXECUTABLE_2} PUBLIC CommonUI)
target_link_libraries (${EXECUTABLE_2} PUBLIC CommonUI_GTK)

# add PCH
target_precompile_headers (${EXECUTABLE_2}
                           REUSE_FROM ${EXECUTABLE})

############## next target ###############
set (EXECUTABLE_3 gtk_3)

set (${EXECUTABLE_3}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_3.cpp
     test_i_gtk_callbacks.cpp
     test_i_gtk_callbacks.h
     test_i_gtk_defines.h)

add_executable (${EXECUTABLE_3}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE_3} PROPERTY FOLDER "test_i")

target_sources (${EXECUTABLE_3}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_3}_EXE_SRCS})

#add_dependencies (${EXECUTABLE_3} ACE)

add_dependencies (${EXECUTABLE_3} Common)
add_dependencies (${EXECUTABLE_3} CommonLog)
if (GTKGL_SUPPORT)
 add_dependencies (${EXECUTABLE_3} CommonOpenGL)
endif (GTKGL_SUPPORT)
add_dependencies (${EXECUTABLE_3} CommonTimer)
add_dependencies (${EXECUTABLE_3} CommonUI)
add_dependencies (${EXECUTABLE_3} CommonUI_GTK)

#add_dependencies (${EXECUTABLE_3} Common_Test_I)

if (UNIX)
 if (CMAKE_COMPILER_IS_GNUCXX)
  target_link_options (${EXECUTABLE_3} PUBLIC "-rdynamic")
 else ()
  target_link_options (${EXECUTABLE_3} PUBLIC "-Wl,--export-dynamic")
 endif (CMAKE_COMPILER_IS_GNUCXX)
endif (UNIX)

if (UNIX)
 target_link_libraries (${EXECUTABLE_3} PUBLIC X11)
 target_link_libraries (${EXECUTABLE_3} PUBLIC GL)
elseif (WIN32)
 target_link_libraries (${EXECUTABLE_3} PUBLIC OpenGL32)
endif (UNIX)
target_link_libraries (${EXECUTABLE_3} PUBLIC ${GTK_LIBRARIES})

target_link_libraries (${EXECUTABLE_3} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_3} PUBLIC Common)
target_link_libraries (${EXECUTABLE_3} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE_3} PUBLIC CommonOpenGL)
target_link_libraries (${EXECUTABLE_3} PUBLIC CommonTimer)
target_link_libraries (${EXECUTABLE_3} PUBLIC CommonUI)
target_link_libraries (${EXECUTABLE_3} PUBLIC CommonUI_GTK)

# add PCH
target_precompile_headers (${EXECUTABLE_3}
                           REUSE_FROM ${EXECUTABLE})

############## next target ###############
if (WEBKIT_SUPPORT OR CEF_SUPPORT)
 set (EXECUTABLE_4 gtk_4)

 set (${EXECUTABLE_4}_EXE_SRCS
      #     stdafx.cpp
      stdafx.h
      test_i_4.cpp
      test_i_gtk_callbacks.cpp
      test_i_gtk_callbacks.h
      test_i_gtk_defines.h)

 add_executable (${EXECUTABLE_4}
                 EXCLUDE_FROM_ALL)

 set_property (TARGET ${EXECUTABLE_4} PROPERTY FOLDER "test_i")

 target_sources (${EXECUTABLE_4}
#                PRIVATE stdafx.cpp
                 PRIVATE stdafx.h
                 PRIVATE ${${EXECUTABLE_4}_EXE_SRCS})

#add_dependencies (${EXECUTABLE_4} ACE)

 add_dependencies (${EXECUTABLE_4} Common)
 add_dependencies (${EXECUTABLE_4} CommonLog)
 if (GTKGL_SUPPORT)
  add_dependencies (${EXECUTABLE_4} CommonOpenGL)
 endif (GTKGL_SUPPORT)
 add_dependencies (${EXECUTABLE_4} CommonTimer)
 add_dependencies (${EXECUTABLE_4} CommonUI)
 add_dependencies (${EXECUTABLE_4} CommonUI_GTK)

#add_dependencies (${EXECUTABLE_4} Common_Test_I)

 if (UNIX)
  if (CMAKE_COMPILER_IS_GNUCXX)
   target_link_options (${EXECUTABLE_4} PUBLIC "-rdynamic")
  else ()
   target_link_options (${EXECUTABLE_4} PUBLIC "-Wl,--export-dynamic")
  endif (CMAKE_COMPILER_IS_GNUCXX)
 endif (UNIX)

 if (CEF_SUPPORT)
  target_link_libraries (${EXECUTABLE_4} PUBLIC ${CEF_LIBRARIES})
 endif (CEF_SUPPORT)
 if (WEBKIT_SUPPORT)
  target_link_libraries (${EXECUTABLE_4} PUBLIC ${WEBKIT_LIBRARIES})
 endif (WEBKIT_SUPPORT)

 if (UNIX)
  target_link_libraries (${EXECUTABLE_4} PUBLIC X11)
  target_link_libraries (${EXECUTABLE_4} PUBLIC GL)
 elseif (WIN32)
  target_link_libraries (${EXECUTABLE_4} PUBLIC OpenGL32)
 endif (UNIX)
 target_link_libraries (${EXECUTABLE_4} PUBLIC ${GTK_LIBRARIES})

 target_link_libraries (${EXECUTABLE_4} PUBLIC ${ACE_LIBRARY})

 target_link_libraries (${EXECUTABLE_4} PUBLIC Common)
 target_link_libraries (${EXECUTABLE_4} PUBLIC CommonLog)
 target_link_libraries (${EXECUTABLE_4} PUBLIC CommonOpenGL)
 target_link_libraries (${EXECUTABLE_4} PUBLIC CommonTimer)
 target_link_libraries (${EXECUTABLE_4} PUBLIC CommonUI)
 target_link_libraries (${EXECUTABLE_4} PUBLIC CommonUI_GTK)

# add PCH
 target_precompile_headers (${EXECUTABLE_4}
                            REUSE_FROM ${EXECUTABLE})
endif (WEBKIT_SUPPORT OR CEF_SUPPORT)

############## next target ###############
set (EXECUTABLE_5 gtk_5)

set (${EXECUTABLE_5}_EXE_SRCS
#     stdafx.cpp
     stdafx.h
     test_i_5.cpp)

add_executable (${EXECUTABLE_5}
                EXCLUDE_FROM_ALL)

set_property (TARGET ${EXECUTABLE_5} PROPERTY FOLDER "test_i")

target_sources (${EXECUTABLE_5}
#                PRIVATE stdafx.cpp
                PRIVATE stdafx.h
                PRIVATE ${${EXECUTABLE_5}_EXE_SRCS})

#add_dependencies (${EXECUTABLE_5} ACE)

add_dependencies (${EXECUTABLE_5} Common)
add_dependencies (${EXECUTABLE_5} CommonLog)
add_dependencies (${EXECUTABLE_5} CommonTimer)
add_dependencies (${EXECUTABLE_5} CommonUI)
add_dependencies (${EXECUTABLE_5} CommonUI_GTK)

#add_dependencies (${EXECUTABLE_5} Common_Test_I)

if (UNIX)
 if (CMAKE_COMPILER_IS_GNUCXX)
  target_link_options (${EXECUTABLE_5} PUBLIC "-rdynamic")
 else ()
  target_link_options (${EXECUTABLE_5} PUBLIC "-Wl,--export-dynamic")
 endif (CMAKE_COMPILER_IS_GNUCXX)
endif (UNIX)

target_link_libraries (${EXECUTABLE_5} PUBLIC ${GTK_LIBRARIES})

target_link_libraries (${EXECUTABLE_5} PUBLIC ${ACE_LIBRARY})

target_link_libraries (${EXECUTABLE_5} PUBLIC Common)
target_link_libraries (${EXECUTABLE_5} PUBLIC CommonLog)
target_link_libraries (${EXECUTABLE_5} PUBLIC CommonTimer)
target_link_libraries (${EXECUTABLE_5} PUBLIC CommonUI)
target_link_libraries (${EXECUTABLE_5} PUBLIC CommonUI_GTK)

# add PCH
target_precompile_headers (${EXECUTABLE_5}
                           REUSE_FROM ${EXECUTABLE})

############### installation #############
set (ui_definition_file "")
if (GTK4_USE)
 set (ui_definition_file ${EXECUTABLE}.gtk4)
 file (TO_CMAKE_PATH $ENV{LIB_ROOT}/gtk4/bin GTK_LIB_PATH)
elseif (GTK3_USE)
 set (ui_definition_file ${EXECUTABLE}.gtk3)
 file (TO_CMAKE_PATH $ENV{LIB_ROOT}/gtk3/bin GTK_LIB_PATH)
elseif (GTK2_USE)
 set (ui_definition_file ${EXECUTABLE}.gtk2)
 file (TO_CMAKE_PATH $ENV{LIB_ROOT}/gtk2/bin GTK_LIB_PATH)
endif ()

install (TARGETS ${EXECUTABLE} ${EXECUTABLE_2} ${EXECUTABLE_3}
         EXPORT ${PROJECT_NAME}Targets
         RUNTIME DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
if (WIN32)
 get_filename_component (ACE_LIB_PATH ${ACE_LIBRARY} DIRECTORY)
 set (ACE_DLL_FILE ACE${LIB_FILE_SUFFIX}.dll)
 set (ACE_DLL_FQPATH ${ACE_LIB_PATH}/${ACE_DLL_FILE})
 if (DEFINED ENV{LIB_ROOT})
  file (TO_NATIVE_PATH $ENV{LIB_ROOT} LIB_ROOT)
  string (REPLACE "\\" "\\\\" LIB_ROOT ${LIB_ROOT})
 endif (DEFINED ENV{LIB_ROOT})
 install (FILES ${ACE_DLL_FQPATH}
                ${LIB_ROOT}/assimp/cmake/bin/Release/assimp-vc143-mt.dll
                ${LIB_ROOT}/ffmpeg/libavcodec/avcodec-61.dll
                ${LIB_ROOT}/ffmpeg/libavformat/avformat-61.dll
                ${LIB_ROOT}/ffmpeg/libavutil/avutil-59.dll
                ${LIB_ROOT}/ffmpeg/libswresample/swresample-5.dll
                ${LIB_ROOT}/ffmpeg/libswscale/swscale-8.dll
                ${LIB_ROOT}/freeglut/bin/x64/freeglut.dll
                ${LIB_ROOT}/glew/bin/Release/x64/glew32.dll
                ${LIB_ROOT}/gtk3/bin/libatk-1.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libfreetype-6.dll
                ${LIB_ROOT}/gtk3/bin/libintl-8.dll
                ${LIB_ROOT}/gtk3/bin/libcairo-2.dll
                ${LIB_ROOT}/gtk3/bin/libfontconfig-1.dll
                ${LIB_ROOT}/gtk3/bin/libgio-2.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libglib-2.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libgmodule-2.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libgobject-2.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libgthread-2.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libgdk_pixbuf-2.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libgdk-3-0.dll
                ${LIB_ROOT}/gtk3/bin/libgtk-3-0.dll
                ${LIB_ROOT}/gtk3/bin/libpango-1.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libpangocairo-1.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libpangoft2-1.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libpangowin32-1.0-0.dll
                ${LIB_ROOT}/gtk3/bin/libiconv-2.dll
                ${LIB_ROOT}/gtk3/bin/libpng15-15.dll
                ${LIB_ROOT}/gtk3/bin/liblzma-5.dll
                ${LIB_ROOT}/gtk3/bin/zlib1.dll
                ${LIB_ROOT}/gtk3/bin/libxml2-2.dll
                ${LIB_ROOT}/gtk3/bin/libffi-6.dll
                ${LIB_ROOT}/gtk3/bin/libcairo-gobject-2.dll
                ${LIB_ROOT}/gtk3/bin/libpixman-1-0.dll
                ${LIB_ROOT}/gtk3/bin/libwinpthread-1.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_bzlib_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_freetype_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_fribidi_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_glib_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_harfbuzz_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_lcms_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_libxml_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_lqr_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_MagickCore_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_MagickWand_.dll
                ${LIB_ROOT}/ImageMagick/CORE_RL_zlib_.dll
                ${LIB_ROOT}/libepoxy/bin/epoxy-0.dll
                ${LIB_ROOT}/libpng/build/Release/libpng16.dll
                ${LIB_ROOT}/vcpkg/installed/x64-windows/bin/bz2.dll
                ${LIB_ROOT}/vcpkg/installed/x64-windows/bin/iconv-2.dll
                ${LIB_ROOT}/vcpkg/installed/x64-windows/bin/liblzma.dll
                ${LIB_ROOT}/wxWidgets/lib/vc_x64_dll/wxbase316_xml_vc_x64_custom.dll
                ${LIB_ROOT}/wxWidgets/lib/vc_x64_dll/wxmsw316_core_vc_x64_custom.dll
                ${LIB_ROOT}/wxWidgets/lib/vc_x64_dll/wxmsw316_html_vc_x64_custom.dll
                ${LIB_ROOT}/wxWidgets/lib/vc_x64_dll/wxmsw316_xrc_vc_x64_custom.dll
                ${LIB_ROOT}/zlib/build/Release/zlib.dll
          DESTINATION ${INSTALL_BIN_DIR} COMPONENT test_i)
endif (WIN32)
install (FILES etc/${ui_definition_file}
         DESTINATION "etc/${EXECUTABLE}" COMPONENT config)
install (FILES share/opengl_logo.png
         DESTINATION "${INSTALL_SHARE_DIR}/${EXECUTABLE}" COMPONENT data)

################ launchers ###############
set (ARGS "-l -t")
if (UNIX)
 if (GTK_USE)
  set (ARGS "-g./etc/${ui_definition_file} ${ARGS}")
 elseif (WXWIDGETS_USE)
  set (ENVIRONMENT "DISPLAY=:0")
 endif ()
elseif (WIN32)
 if (GTK_USE)
  set (ARGS "-g.\\\\etc\\\\${ui_definition_file} ${ARGS}")
 elseif (WXWIDGETS_USE)
 endif ()
endif ()

if (UNIX)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE}" COMMAND)
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS ${ARGS}
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_2}" COMMAND_2)
 create_target_launcher (${EXECUTABLE_2}
                         COMMAND ${COMMAND_2}
                         ARGS ${ARGS}
 #                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_3}" COMMAND_3)
 create_target_launcher (${EXECUTABLE_3}
                         COMMAND ${COMMAND_3}
                         ARGS ${ARGS}
 #                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})

 if (WEBKIT_SUPPORT)
  file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_4}" COMMAND_4)
  create_target_launcher (${EXECUTABLE_4}
                          COMMAND ${COMMAND_4}
                          ARGS ${ARGS}
#                         FORWARD_ARGS
                          RUNTIME_LIBRARY_DIRS ${GTK_LIB_PATH}
                                               ${ACE_LIB_PATH}
                          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                          ENVIRONMENT ${ENVIRONMENT})
 endif (WEBKIT_SUPPORT)

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${EXECUTABLE_5}" COMMAND_5)
 create_target_launcher (${EXECUTABLE_5}
                         COMMAND ${COMMAND_5}
                         ARGS ${ARGS}
 #                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})
elseif (WIN32)
 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE}.exe" COMMAND)
 string (REPLACE "\\" "\\\\" COMMAND ${COMMAND})
 file (TO_CMAKE_PATH "${GLEW_LIB_DIR}" GLEW_LIB_PATH)
 file (TO_CMAKE_PATH "${GLUT_LIB_DIR}" GLUT_LIB_PATH)
 file (TO_CMAKE_PATH "${ffmpeg_LIB_DIR}" FFMPEG_LIB_PATH)
 file (TO_CMAKE_PATH "${ImageMagick_LIB_DIR}" IMAGEMAGICK_LIB_PATH)
 file (TO_CMAKE_PATH "${PNG_LIB_DIR}" PNG_LIB_PATH)
 file (TO_CMAKE_PATH "${ASSIMP_LIB_DIR}" ASSIMP_LIB_PATH)
 file (TO_CMAKE_PATH "${GTK_LIB_DIRS}" GTK_LIB_PATH)
 file (TO_CMAKE_PATH "${VCPKG_RELEASE_BIN_DIR}" VCPKG_BIN_PATH)
 file (TO_CMAKE_PATH "${ACE_LIB_DIR}" ACE_LIB_PATH)
 set (ENVIRONMENT "GDK_DEBUG=opengl")
 create_target_launcher (${EXECUTABLE}
                         COMMAND ${COMMAND}
                         ARGS ${ARGS}
#                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GLEW_LIB_PATH}
                                              ${GLUT_LIB_PATH}
                                              ${PNG_LIB_PATH}
                                              ${ASSIMP_LIB_PATH}
                                              ${VCPKG_BIN_PATH}
                                              ${FFMPEG_LIB_PATH}
                                              ${IMAGEMAGICK_LIB_PATH}
                                              ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_2}.exe" COMMAND_2)
 string (REPLACE "\\" "\\\\" COMMAND_2 ${COMMAND_2})
 create_target_launcher (${EXECUTABLE_2}
                         COMMAND ${COMMAND_2}
                         ARGS ${ARGS}
 #                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GLEW_LIB_PATH}
                                              ${LIBXML2_LIB_PATH}
                                              ${ASSIMP_LIB_PATH}
                                              ${PNG_LIB_PATH}
                                              ${VCPKG_BIN_PATH}
                                              ${FFMPEG_LIB_PATH}
                                              ${IMAGEMAGICK_LIB_PATH}
#                                              ${LIBGLADE_LIB_PATH}
                                              ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_3}.exe" COMMAND_3)
 string (REPLACE "\\" "\\\\" COMMAND_3 ${COMMAND_3})
 create_target_launcher (${EXECUTABLE_3}
                         COMMAND ${COMMAND_3}
                         ARGS ${ARGS}
 #                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GLEW_LIB_PATH}
                                              ${LIBXML2_LIB_PATH}
                                              ${ASSIMP_LIB_PATH}
                                              ${PNG_LIB_PATH}
                                              ${VCPKG_BIN_PATH}
                                              ${FFMPEG_LIB_PATH}
                                              ${IMAGEMAGICK_LIB_PATH}
#                                              ${LIBGLADE_LIB_PATH}
                                              ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})

 if (CEF_SUPPORT)
  file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_4}.exe" COMMAND_4)
  string (REPLACE "\\" "\\\\" COMMAND_4 ${COMMAND_4})
  file (TO_CMAKE_PATH "${CEF_BIN_DIR}" CEF_BIN_PATH)
  create_target_launcher (${EXECUTABLE_4}
                          COMMAND ${COMMAND_4}
                          ARGS ${ARGS}
 #                         FORWARD_ARGS
                          RUNTIME_LIBRARY_DIRS ${GLEW_LIB_PATH}
                                               ${LIBXML2_LIB_PATH}
                                               ${ASSIMP_LIB_PATH}
                                               ${PNG_LIB_PATH}
                                               ${VCPKG_BIN_PATH}
                                               ${FFMPEG_LIB_PATH}
                                               ${IMAGEMAGICK_LIB_PATH}
#                                               ${LIBGLADE_LIB_PATH}
                                               ${CEF_BIN_PATH}
                                               ${GTK_LIB_PATH}
                                               ${ACE_LIB_PATH}
                          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                          ENVIRONMENT ${ENVIRONMENT})
 endif (CEF_SUPPORT)

 file (TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_BUILD_TYPE}/${EXECUTABLE_5}.exe" COMMAND_5)
 string (REPLACE "\\" "\\\\" COMMAND_5 ${COMMAND_5})
 create_target_launcher (${EXECUTABLE_5}
                         COMMAND ${COMMAND_5}
                         ARGS ${ARGS}
 #                         FORWARD_ARGS
                         RUNTIME_LIBRARY_DIRS ${GLEW_LIB_PATH}
                                              ${GTK_LIB_PATH}
                                              ${ACE_LIB_PATH}
                         WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE}
                         ENVIRONMENT ${ENVIRONMENT})
endif ()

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
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GTK_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GTK_LIB_PATH};${ACE_LIB_PATH};%PATH%")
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
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GTK_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GTK_LIB_PATH};${ACE_LIB_PATH};%PATH%")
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
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GTK_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GTK_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)

if (WEBKIT_SUPPORT OR CEF_SUPPORT)
 add_test (NAME ${EXECUTABLE_4}_test
           COMMAND ${COMMAND_4} -l -t
           WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE})
 set_tests_properties (${EXECUTABLE_4}_test
                       PROPERTIES
                       LABELS interactiveGUI)
 if (WIN32)
  set_tests_properties (${EXECUTABLE_4}_test
                        PROPERTIES
                        ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GTK_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GTK_LIB_PATH};${ACE_LIB_PATH};%PATH%")
 endif (WIN32)
endif (WEBKIT_SUPPORT OR CEF_SUPPORT)

add_test (NAME ${EXECUTABLE_5}_test
          COMMAND ${COMMAND_5} -l -t
          WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_i/ui/${EXECUTABLE})
set_tests_properties (${EXECUTABLE_5}_test
                      PROPERTIES
                      LABELS interactiveGUI)
if (WIN32)
 set_tests_properties (${EXECUTABLE_5}_test
                       PROPERTIES
                       ENVIRONMENT_MODIFICATION "PATH=path_list_append:${GTK_LIB_PATH};PATH=path_list_append:${ACE_LIB_PATH}")
#                       ENVIRONMENT "PATH=${GTK_LIB_PATH};${ACE_LIB_PATH};%PATH%")
endif (WIN32)
