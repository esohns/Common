# definitions
if (CMAKE_BUILD_TYPE STREQUAL Debug)
 add_definitions (-D_DEBUG)
endif (CMAKE_BUILD_TYPE STREQUAL Debug)

if (CMAKE_BUILD_TYPE STREQUAL Release)
 add_definitions (-DACE_NDEBUG)
endif (CMAKE_BUILD_TYPE STREQUAL Release)

if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 # *NOTE*: rely on targetver.h alone
 remove_definitions (-DWINVER)
 remove_definitions (-D_WIN32_WINNT)

 # *TODO*: remove these and use appropriate #ifdefs in the code !
# remove_definitions (-DUNICODE -D_UNICODE)
 add_definitions (-D_MBCS)
 add_compile_options (/UUNICODE /U_UNICODE)

 add_definitions (-D_CRT_SECURE_NO_WARNINGS)
 add_definitions (-D_WINSOCK_DEPRECATED_NO_WARNINGS)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
 add_definitions (-D_GNU_SOURCE)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

# optimizations
# ASAN
option (ASAN_USE "use address sanitizer" OFF)
if (ASAN_USE)
 if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  add_compile_options (-fsanitize=address)
  add_compile_options (-fno-omit-frame-pointer)
  add_link_options (-fsanitize=address)
 elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  add_compile_options (/fsanitize=address)
  add_compile_definitions (_DISABLE_OPTIONAL_ANNOTATION=1)
  add_compile_definitions (_DISABLE_STRING_ANNOTATION=1)
  add_compile_definitions (_DISABLE_VECTOR_ANNOTATION=1)

  get_filename_component (ASAN_LIB_PATH ${CL_PATH} DIRECTORY)
  # launcher settings
  set (RUNTIME_LIBRARY_DIRS "${RUNTIME_LIBRARY_DIRS};${ASAN_LIB_PATH}")
  set (ENVIRONMENT "${ENVIRONMENT};ASAN_VCASAN_DEBUGGING=1")
 endif ()
endif (ASAN_USE)

# information
if (CMAKE_BUILD_TYPE STREQUAL Debug)
 if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  add_compile_options (-Wall)
 endif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
endif (CMAKE_BUILD_TYPE STREQUAL Debug)

if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
 add_compile_options (-Wno-pragma-pack)
 add_compile_options (-Wno-\#pragma-messages)
 add_compile_options (-Wno-register)
# add_compile_options (-fPIC)
# add_compile_options (-stdlib=libstdc++)
# add_compile_options (-std=c++17)
# add_definitions (-D_GLIBCXX_USE_CXX11_ABI=0)
# add_definitions (-D_GNU_SOURCE)
# add_definitions (-D__GNUC__=4)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")

# performance
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 add_compile_options (/MP)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")

##########################################

# linker options
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 if (CMAKE_BUILD_TYPE STREQUAL Debug)
  # Remove /RTC1 (Incompatible with ASan in Debug builds)
  string (REGEX REPLACE "/RTC(su|[1su])" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
  string (REGEX REPLACE "/RTC(su|[1su])" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
 endif (CMAKE_BUILD_TYPE STREQUAL Debug)

 # Disable incremental linking
 foreach (FLAG_TYPE EXE MODULE SHARED STATIC)
  string (REGEX REPLACE "/INCREMENTAL* " "/INCREMENTAL:NO " CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG "${CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG}")
  string (REPLACE "/EDITANDCONTINUE"     ""                 CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG "${CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG}")
  set (CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG "${CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG}"
       CACHE STRING "Overriding default debug ${FLAG_TYPE} linker flags." FORCE)
  mark_as_advanced (CMAKE_${FLAG_TYPE}_LINKER_FLAGS_DEBUG)

  string (REGEX REPLACE "/INCREMENTAL* " "/INCREMENTAL:NO " CMAKE_${FLAG_TYPE}_LINKER_FLAGS_RELEASE "${CMAKE_${FLAG_TYPE}_LINKER_FLAGS_RELEASE}")
  set (CMAKE_${FLAG_TYPE}_LINKER_FLAGS_RELEASE "${CMAKE_${FLAG_TYPE}_LINKER_FLAGS_RELEASE}"
       CACHE STRING "Overriding default release ${FLAG_TYPE} linker flags." FORCE)
  mark_as_advanced (CMAKE_${FLAG_TYPE}_LINKER_FLAGS_RELEASE)
 endforeach (FLAG_TYPE EXE MODULE SHARED STATIC)
 add_link_options (/INCREMENTAL:NO)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
