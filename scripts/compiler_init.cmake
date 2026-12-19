# definitions
if (CMAKE_BUILD_TYPE STREQUAL Debug)
 add_definitions (-D_DEBUG)
endif (CMAKE_BUILD_TYPE STREQUAL Debug)

if (CMAKE_BUILD_TYPE STREQUAL Release)
 add_definitions (-DACE_NDEBUG)
endif (CMAKE_BUILD_TYPE STREQUAL Release)

if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 remove_definitions (/DWINVER)
 remove_definitions (/D_WIN32_WINNT)

 add_definitions (-D_CRT_SECURE_NO_WARNINGS)
 add_definitions (-D_WINSOCK_DEPRECATED_NO_WARNINGS)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
 add_definitions (-D_GNU_SOURCE)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

# optimizations
if (CMAKE_BUILD_TYPE STREQUAL Debug)
 if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  add_compile_options (-fsanitize=address)
  add_compile_options (-fno-omit-frame-pointer)
  add_link_options (-fsanitize=address)
 endif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
endif (CMAKE_BUILD_TYPE STREQUAL Debug)

# information
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
 add_compile_options (-Wall)
endif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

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
#  set (MSVC_INCREMENTAL_YES_FLAG "/INCREMENTAL:NO")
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
endif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
