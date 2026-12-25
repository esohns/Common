set (CEF_SUPPORT_DEFAULT ON)
if (UNIX)
 if (CEF_LIBRARY)
  set (CEF_FOUND TRUE)
  set (CEF_INCLUDE_DIRS "${CEF_INCLUDE_DIRS}")
  set (CEF_LIBRARIES "${CEF_LIBRARY}")
 endif (CEF_LIBRARY)
elseif (WIN32)
 find_library (CEF_LIBRARY libcef.lib
               PATHS $ENV{LIB_ROOT}/cefcapi/cef_extracted
               PATH_SUFFIXES ${CMAKE_BUILD_TYPE}
               DOC "searching for libcef.lib")
 find_library (CEF_DLL_WRAPPER_LIBRARY libcef_dll_wrapper.lib
               PATHS $ENV{LIB_ROOT}/cefcapi/cef_extracted/build/msvc
               PATH_SUFFIXES libcef_dll_wrapper
               DOC "searching for libcef_dll_wrapper.lib")
 if (CEF_LIBRARY AND CEF_DLL_WRAPPER_LIBRARY)
  set (CEF_FOUND TRUE)
  set (CEF_INCLUDE_DIRS "$ENV{LIB_ROOT}/cefcapi/cef_extracted")
  set (CEF_LIBRARIES "${CEF_LIBRARY};${CEF_DLL_WRAPPER_LIBRARY}")
  set (CEF_BIN_DIR "$ENV{LIB_ROOT}/cefcapi/cef_extracted/${CMAKE_BUILD_TYPE}")
 endif (CEF_LIBRARY AND CEF_DLL_WRAPPER_LIBRARY)
endif ()

if (CEF_FOUND)
 option (CEF_SUPPORT "enable CEF support" ${CEF_SUPPORT_DEFAULT})
 if (CEF_SUPPORT)
  add_definitions (-DCEF_SUPPORT)
 endif (CEF_SUPPORT)
endif (CEF_FOUND)
