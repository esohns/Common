#include(CMakeForceCompiler) #Disables checks

if (UNIX)
 set (CMAKE_SYSTEM_NAME Linux)
elseif (WIN32)
 set (CMAKE_SYSTEM_NAME Windows)
 set (CMAKE_SYSTEM_VERSION 8) # targeting Windows 8 and above
endif ()

set (CMAKE_HOST_ARCHITECTURE "x64")
