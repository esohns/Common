# *NOTE*: this finds qt3/qt4 only
find_package (Qt CONFIG COMPONENTS Core Gui Widgets)
if (QT3_INSTALLED)
 message (STATUS "qt3 found")
 set (QT3_FOUND ON)
elseif (QT4_INSTALLED)
 message (STATUS "qt4 found")
 set (QT4_FOUND ON)
endif ()
set (Qt5_DIR $ENV{QT5_DIR})
find_package (Qt5 CONFIG COMPONENTS Core Gui Widgets)
if (Qt5_FOUND)
 message (STATUS "qt5 found")
 set (QT5_FOUND ON)
# set (AUTOMOC_EXECUTABLE "$ENV{QT5_DIR}/../../../bin/moc.exe")
# set (AUTOUIC_EXECUTABLE "$ENV{QT5_DIR}/../../../bin/uic.exe")
# message (STATUS "Qt5Widgets_INCLUDE_DIRS: ${Qt5Widgets_INCLUDE_DIRS}")
 set (QT_INCLUDE_DIRS "${Qt5Core_INCLUDE_DIRS};${Qt5Gui_INCLUDE_DIRS};${Qt5Widgets_INCLUDE_DIRS}")
 if (UNIX)
  set (QT_LIBRARIES "Qt5Core;Qt5Gui;Qt5Widgets")
 elseif (WIN32)
  set (QT5_CORE_LIB_FILE Qt5Core.lib)
  find_library (QT5_CORE_LIBRARY ${QT5_CORE_LIB_FILE}
                PATHS $ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64
                PATH_SUFFIXES lib
                DOC "searching for ${QT5_CORE_LIB_FILE}")
  set (QT5_GUI_LIB_FILE Qt5Gui.lib)
  find_library (QT5_GUI_LIBRARY ${QT5_GUI_LIB_FILE}
                PATHS $ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64
                PATH_SUFFIXES lib
                DOC "searching for ${QT5_GUI_LIB_FILE}")
  set (QT5_WIDGETS_LIB_FILE Qt5Widgets.lib)
  find_library (QT5_WIDGETS_LIBRARY ${QT5_WIDGETS_LIB_FILE}
                PATHS $ENV{LIB_ROOT}/qt/5.15.2/msvc2019_64
                PATH_SUFFIXES lib
                DOC "searching for ${QT5_WIDGETS_LIB_FILE}")
  set (QT_LIBRARIES "${QT5_CORE_LIBRARY};${QT5_GUI_LIBRARY};${QT5_WIDGETS_LIBRARY}")
 endif ()
 set (QT5_LIB_DIR "$ENV{QT5_DIR}/../../../bin")
endif (Qt5_FOUND)
find_package (Qt6 COMPONENTS Core Gui Widgets)
if (Qt6_FOUND)
 message (STATUS "qt6 found")
 set (QT6_FOUND ON)
 if (UNIX)
  list (APPEND Qt6Gui_INCLUDE_DIRS "/usr/include/qt6/QtGui")
 endif (UNIX)
 set (QT_INCLUDE_DIRS "${Qt6Core_INCLUDE_DIRS};${Qt6Gui_INCLUDE_DIRS};${Qt6Widgets_INCLUDE_DIRS}")
 get_target_property (QT_CORE_LIB Qt6::Core IMPORTED_LOCATION)
 get_target_property (QT_GUI_LIB Qt6::Gui IMPORTED_LOCATION)
 get_target_property (QT_WIDGETS_LIB Qt6::Widgets IMPORTED_LOCATION)
 set (QT_LIBRARIES "${QT_CORE_LIB};${QT_GUI_LIB};${QT_WIDGETS_LIB}")
 set (QT6_LIB_DIR "$ENV{QT6_DIR}/../../../bin")
endif (Qt6_FOUND)
if (QT3_FOUND OR QT4_FOUND OR QT5_FOUND OR QT6_FOUND)
 option (QT_SUPPORT "enable qt support" ON)
 if (QT_SUPPORT)
  add_definitions (-DQT_SUPPORT)
  if (Qt6_FOUND)
   # *TODO*: these need to be set only when QT6 is actually USEd, i.e. move
   #         these to a SetQTVersion.cmake
   set (CMAKE_CXX_STANDARD 17)
   set (CMAKE_CXX_STANDARD_REQUIRED YES)

   add_definitions (-DQT_NO_VERSION_TAGGING)

   if (MSVC)
    add_compile_options (/Zc:__cplusplus /permissive-)
   endif (MSVC)
  endif (Qt6_FOUND)
 endif (QT_SUPPORT)
endif (QT3_FOUND OR QT4_FOUND OR QT5_FOUND OR QT6_FOUND)
