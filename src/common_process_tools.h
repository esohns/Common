/***************************************************************************
 *   Copyright (C) 2009 by Erik Sohns   *
 *   erik.sohns@web.de   *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

#ifndef COMMON_PROCESS_TOOLS_H
#define COMMON_PROCESS_TOOLS_H

#if defined (ACE_WIN32) || defined (ACE_WIN64)
#else
#include "unistd.h"
#endif // ACE_WIN32 || ACE_WIN64

#include <string>
#include <vector>
#if defined (ACE_WIN32) || defined (ACE_WIN64)
#else
#if defined (X11_SUPPORT)
struct _XDisplay;
#endif // X11_SUPPORT
#endif // ACE_WIN32 || ACE_WIN64

#include "ace/ace_wchar.h"
#include "ace/Global_Macros.h"
#include "ace/OS_NS_Thread.h"

class Common_Process_Tools
{
 public:
  static std::string toString (int,           // argc
                               ACE_TCHAR*[]); // argv

  // *NOTE*: this uses system(3), piping stdout into a temporary file
  //         --> the command line must not have piped stdout already
  // *TODO*: while this should work on most platforms, there are more efficient
  //         alternatives (e.g. see also: man popen() for Linux)
  // *TODO*: enhance the API to return the exit status
  static bool command (const std::string&, // command line
                       int&,               // return value: exit status
                       std::string&,       // return value: stdout
                       bool = true);       // return stdout

#if defined (ACE_WIN32) || defined (ACE_WIN64)
  static std::vector<HWND> window (pid_t); // process id
#else
#if defined (X11_SUPPORT)
  static unsigned long window (pid_t); // process id
#endif // X11_SUPPORT
#endif // ACE_WIN32 || ACE_WIN64

  // *NOTE*: the Windows implementation relies on the 'tasklist.exe' command
  // *NOTE*: the Linux implementation relies on the 'pidofproc' command, which
  //         may not be available on all versions of all distributions
  // *TODO*: parse /proc manually, or find a better alternative (e.g. 'libproc',
  //         testing for 'PID-files' in /var/run, ...)
  // *NOTE*: returns 0 on failure
  static std::vector<pid_t> id (const std::string&); // executable (base-)name
  // *NOTE*: the Windows implementation relies on the 'taskkill.exe' command
  static bool kill (pid_t);

  // *NOTE*: (on Win32) names set with RaiseException (0x406D1388,...) cannot be
  //         retrieved with GetThreadDescription(), so this may fail
  static std::string name (const ACE_Thread_ID&); // thread id

#if defined (ACE_WIN32) || defined (ACE_WIN64)
#else
  // *NOTE*: as used by polkit (i.e. queries /proc/self/stat)
  static ACE_UINT64 getStartTime ();
#endif // ACE_WIN32 || ACE_WIN64

 private:
  ACE_UNIMPLEMENTED_FUNC (Common_Process_Tools ())
  ACE_UNIMPLEMENTED_FUNC (~Common_Process_Tools ())
  ACE_UNIMPLEMENTED_FUNC (Common_Process_Tools (const Common_Process_Tools&))
  ACE_UNIMPLEMENTED_FUNC (Common_Process_Tools& operator= (const Common_Process_Tools&))

  // helper methods
#if defined (ACE_WIN32) || defined (ACE_WIN64)
#else
#if defined (X11_SUPPORT)
 static pid_t id (struct _XDisplay&, // display handle
                  unsigned long,     // window id (XID)
                  unsigned long);    // _NET_WM_PID (!) atom
  static void recurseSearchWindow (struct _XDisplay&,            // display handle
                                   unsigned long,                // window id (XID)
                                   unsigned long,                // _NET_WM_PID (!) atom
                                   pid_t,                        // process id
                                   std::vector<unsigned long>&); // in/out result
#endif // X11_SUPPORT
#endif // ACE_WIN32 || ACE_WIN64
};

#endif
