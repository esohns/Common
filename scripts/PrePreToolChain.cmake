#include(CMakeForceCompiler) #Disables checks

if (UNIX)
 set (SYSTEM_NAME Linux)
elseif (WIN32)
 set (SYSTEM_NAME Windows)
 set (SYSTEM_VERSION 6.2) # targeting Windows 8 and above
endif ()

set (CMAKE_HOST_ARCHITECTURE "x64")
