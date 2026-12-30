if (UNIX)
 include (FindPkgConfig)
 pkg_check_modules (PKG_TESSERACT tesseract lept)
 if (PKG_TESSERACT_FOUND)
  set (TESSERACT_FOUND TRUE)
  set (TESSERACT_INCLUDE_DIRS ${PKG_TESSERACT_INCLUDE_DIRS})
  set (TESSERACT_LIBRARIES ${PKG_TESSERACT_LIBRARIES})
 endif (PKG_TESSERACT_FOUND)
elseif (WIN32)
 if (VCPKG_USE)
  find_package (tesseract)
  if (tesseract_FOUND)
   message (STATUS "found tesseract")
   set (TESSERACT_FOUND TRUE)
   set (TESSERACT_INCLUDE_DIRS ${VCPKG_INCLUDE_DIR})
   set (TESSERACT_LIB_DIR ${VCPKG_BIN_DIR})
  endif (tesseract_FOUND)
 endif (VCPKG_USE)
 if (NOT TESSERACT_FOUND)
  set (LEPTONICA_LIB "leptonica-1.88.0${LIB_FILE_SUFFIX}.lib")
  find_library (LEPTONICA_LIBRARY
                NAMES ${LEPTONICA_LIB}
                PATHS "$ENV{LIB_ROOT}/leptonica/build/src"
                PATH_SUFFIXES ${CMAKE_BUILD_TYPE}
                NO_DEFAULT_PATH)
  set (TESSERACT_LIB "tesseract55${LIB_FILE_SUFFIX}.lib")
  find_library (TESSERACT_LIBRARY
                NAMES ${TESSERACT_LIB}
                PATHS "$ENV{LIB_ROOT}/tesseract/build"
                PATH_SUFFIXES ${CMAKE_BUILD_TYPE}
                NO_DEFAULT_PATH)
  if (LEPTONICA_LIBRARY AND TESSERACT_LIBRARY)
   message (STATUS "found tesseract")
   set (TESSERACT_FOUND TRUE)
   set (TESSERACT_INCLUDE_DIRS "$ENV{LIB_ROOT}/leptonica/src;$ENV{LIB_ROOT}/leptonica/build/src;$ENV{LIB_ROOT}/tesseract/include;$ENV{LIB_ROOT}/tesseract/build/include")
   set (TESSERACT_LIBRARIES "${LEPTONICA_LIBRARY};${TESSERACT_LIBRARY}")
   set (TESSERACT_LIB_DIR "$ENV{LIB_ROOT}/leptonica/build/bin/${CMAKE_BUILD_TYPE};$ENV{LIB_ROOT}/tesseract/build/bin/${CMAKE_BUILD_TYPE}")
  else ()
   message (WARNING "could not find tesseract, continuing")
  endif (LEPTONICA_LIBRARY AND TESSERACT_LIBRARY)
 endif (NOT TESSERACT_FOUND)
endif ()

if (TESSERACT_FOUND)
 option (TESSERACT_SUPPORT "tesseract support" TRUE)
 if (TESSERACT_SUPPORT)
  add_definitions (-DTESSERACT_SUPPORT)
 endif (TESSERACT_SUPPORT)
endif (TESSERACT_FOUND)

