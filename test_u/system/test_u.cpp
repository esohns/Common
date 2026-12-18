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
#include "stdafx.h"

#include <iostream>
#include <sstream>
#include <string>

#include "ace/ACE.h"
#include "ace/Get_Opt.h"
#include "ace/High_Res_Timer.h"
#if defined (ACE_WIN32) || defined (ACE_WIN64)
#include "ace/Init_ACE.h"
#endif // ACE_WIN32 || ACE_WIN64
#include "ace/Log_Msg.h"
#include "ace/Profile_Timer.h"

#include "common_macros.h"
#include "common_os_tools.h"
#include "common_process_tools.h"
#include "common_tools.h"

#include "common_log_tools.h"

#include "common_timer_tools.h"

//////////////////////////////////////////

enum Test_U_ModeType
{
  TEST_U_MODE_DEFAULT = 0,
  TEST_U_MODE_FIND,
  ////////////////////////////////////////
  TEST_U_MODE_MAX,
  TEST_U_MODE_INVALID
};

#define TEST_U_DEFAULT_COMMAND "sox -h"

void
do_print_usage (const std::string& programName_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_print_usage"));

  // enable verbatim boolean output
  std::cout.setf (std::ios::boolalpha);

  std::cout << ACE_TEXT_ALWAYS_CHAR ("usage: ")
            << programName_in
            << ACE_TEXT_ALWAYS_CHAR (" [OPTIONS]")
            << std::endl << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("currently available options:")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-c          : command [")
            << ACE_TEXT_ALWAYS_CHAR (TEST_U_DEFAULT_COMMAND)
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l          : log to a file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-m [INTEGER]: program mode [")
            << TEST_U_MODE_DEFAULT
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-t          : trace information [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-v          : print version and exit [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
}

bool
do_process_arguments (int argc_in,
                      ACE_TCHAR* argv_in[], // cannot be const...
                      enum Test_U_ModeType& mode_out,
                      std::string& command_out,
                      bool& logToFile_out,
                      bool& traceInformation_out,
                      bool& printVersionAndExit_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  // initialize results
  mode_out = TEST_U_MODE_DEFAULT;
  command_out = ACE_TEXT_ALWAYS_CHAR (TEST_U_DEFAULT_COMMAND);
  logToFile_out = false;
  traceInformation_out = false;
  printVersionAndExit_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("c:lm:tv"),
                               1,                         // skip command name
                               1,                         // report parsing errors
                               ACE_Get_Opt::PERMUTE_ARGS, // ordering
                               0);                        // for now, don't use long options

  int option_i = 0;
  while ((option_i = argument_parser ()) != EOF)
  {
    switch (option_i)
    {
      case 'c':
      {
        command_out = ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
        break;
      }
      case 'l':
      {
        logToFile_out = true;
        break;
      }
      case 'm':
      {
        std::istringstream converter;
        converter.str (ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ()));
        int mode_i;
        converter >> mode_i;
        mode_out = static_cast<enum Test_U_ModeType> (mode_i);
        break;
      }
      case 't':
      {
        traceInformation_out = true;
        break;
      }
      case 'v':
      {
        printVersionAndExit_out = true;
        break;
      }
      // error handling
      case ':':
      {
        ACE_DEBUG ((LM_ERROR,
                    ACE_TEXT ("option \"%c\" requires an argument, aborting\n"),
                    argument_parser.opt_opt ()));
        return false;
      }
      case '?':
      {
        ACE_DEBUG ((LM_ERROR,
                    ACE_TEXT ("unrecognized option \"%s\", aborting\n"),
                    ACE_TEXT (argument_parser.last_option ())));
        return false;
      }
      case 0:
      {
        ACE_DEBUG ((LM_ERROR,
                    ACE_TEXT ("found long option \"%s\", aborting\n"),
                    ACE_TEXT (argument_parser.long_option ())));
        return false;
      }
      default:
      {
        ACE_DEBUG ((LM_ERROR,
                    ACE_TEXT ("parse error, aborting\n")));
        return false;
      }
    } // end SWITCH
  } // end WHILE

  return true;
}

void
do_work (int argc_in,
         ACE_TCHAR* argv_in[],
         enum Test_U_ModeType mode_in,
         const std::string& command_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

  switch (mode_in)
  {
    case TEST_U_MODE_DEFAULT:
    {
      std::string commandline_string = command_in;
      int exit_status = 0;
      std::string output_string;
      if (!Common_Process_Tools::command (commandline_string,
                                          exit_status,
                                          output_string,
                                          true)) // return stdout
      {
        ACE_DEBUG ((LM_ERROR,
                   ACE_TEXT ("failed to Common_Process_Tools::command(\"%s\"): %d, returning\n"),
                   ACE_TEXT (commandline_string.c_str ()),
                   exit_status));
        return;
      } // end IF
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT ("\"%s\" returned %d: \"%s\"\n"),
                  ACE_TEXT (commandline_string.c_str ()),
                  exit_status,
                  ACE_TEXT (output_string.c_str ())));

      break;
    }
    case TEST_U_MODE_FIND:
    {
      std::string command_path_string;
      if (!Common_OS_Tools::isInstalled (command_in,
                                         command_path_string))
      {
        ACE_DEBUG ((LM_INFO,
                    ACE_TEXT ("program (was: \"%s\") not found, returning\n"),
                    ACE_TEXT (command_in.c_str ())));
        return;
      } // end IF
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT ("found program \"%s\" here: \"%s\"\n"),
                  ACE_TEXT (command_in.c_str ()),
                  ACE_TEXT (command_path_string.c_str ())));

      break;
    }
    default:
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("invalid/unknown mode (was: %d), returning\n"),
                  mode_in));
      break;
    }
  } // end SWITCH

  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("finished working\n")));

//error:
//  ;
}

COMMON_DEFINE_PRINTVERSION_FUNCTION (do_print_version, COMMON_MAKE_VERSION_STRING_VARIABLE (programName_in, ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_VERSION_FULL), version_string), version_string)

int
ACE_TMAIN (int argc_in,
           ACE_TCHAR* argv_in[])
{
  COMMON_TRACE (ACE_TEXT ("::main"));

  int result = EXIT_FAILURE;

  // step0: initialize
  // *PORTABILITY*: on Windows, initialize ACE
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  int result_2 = ACE::init ();
  if (unlikely (result_2 == -1))
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE::init(): \"%m\", aborting\n")));
    return EXIT_FAILURE;
  } // end IF
#endif // ACE_WIN32 || ACE_WIN64

  ACE_Profile_Timer process_profile;
  process_profile.start ();

  enum Test_U_ModeType mode_type_e = TEST_U_MODE_DEFAULT;
  std::string command_line_string =
    ACE_TEXT_ALWAYS_CHAR (TEST_U_DEFAULT_COMMAND);
  bool trace_information_b = false;
  bool log_to_file = false;
  bool print_version_and_exit_b = false;
  std::string log_file_name;
  ACE_High_Res_Timer timer;
  ACE_Time_Value working_time;

  if (!do_process_arguments (argc_in,
                             argv_in,
                             mode_type_e,
                             command_line_string,
                             log_to_file,
                             trace_information_b,
                             print_version_and_exit_b))
  {
    do_print_usage (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    goto clean;
  } // end IF

  // step1d: initialize logging and/or tracing
  if (log_to_file)
    log_file_name = Common_Log_Tools::getLogFilename (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));
  if (!Common_Log_Tools::initialize (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)), // program name
                                     log_file_name,                                     // log file name
                                     false,                                             // log to syslog ?
                                     false,                                             // trace messages ?
                                     trace_information_b,                               // debug messages ?
                                     NULL))                                             // logger ?
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to Common_Log_Tools::initialize(), aborting\n")));

    goto clean;
  } // end IF

  if (print_version_and_exit_b)
  {
    do_print_version (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    result = EXIT_SUCCESS;

    goto clean;
  } // end IF

  timer.start ();
  do_work (argc_in,
           argv_in,
           mode_type_e,
           command_line_string);
  timer.stop ();

  timer.elapsed_time (working_time);
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("total working time (h:m:s.us): \"%s\"...\n"),
              ACE_TEXT (Common_Timer_Tools::periodToString (working_time).c_str ())));

  result = EXIT_SUCCESS;

clean:
  Common_Log_Tools::finalize ();

#if defined (ACE_WIN32) || defined (ACE_WIN64)
  result_2 = ACE::fini ();
  if (result_2 == -1)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE::fini(): \"%m\", aborting\n")));
    return EXIT_FAILURE;
  } // end IF
#endif // ACE_WIN32 || ACE_WIN64

  return result;
}
