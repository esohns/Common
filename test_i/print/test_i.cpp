#include "stdafx.h"

#if defined (ACE_WIN32) || defined (ACE_WIN64)
#include "Winspool.h"

#if defined (CAIRO_SUPPORT)
#include "cairo.h"
#include "cairo-win32.h"
#endif // CAIRO_SUPPORT
#else
#if defined (CAIRO_SUPPORT)
#include "cairo.h"
#include "cairo-ps.h"
#endif // CAIRO_SUPPORT
#if defined (CUPS_SUPPORT)
#include "cups/cups.h"
#endif // CUPS_SUPPORT
#endif // ACE_WIN32 || ACE_WIN64

#include <iostream>
#include <string>

#include "ace/ACE.h"
#include "ace/Get_Opt.h"
#include "ace/High_Res_Timer.h"
#include "ace/Init_ACE.h"
#include "ace/OS.h"
#include "ace/Profile_Timer.h"
#include "ace/Time_Value.h"

#if defined (HAVE_CONFIG_H)
#include "Common_config.h"
#endif // HAVE_CONFIG_H

#include "common_file_tools.h"
#include "common_macros.h"
#include "common_tools.h"

#include "common_log_tools.h"

#include "common_timer_tools.h"

void
do_print_usage (const std::string& programName_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_print_usage"));

  // enable verbatim boolean output
  std::cout.setf (std::ios::boolalpha);

  // std::string path_root =
  //   Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
  //                                                     ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
  //                                                     false);

  std::cout << ACE_TEXT_ALWAYS_CHAR ("usage: ")
            << programName_in
            << ACE_TEXT_ALWAYS_CHAR (" [OPTIONS]")
            << std::endl
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("currently available options:")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l        : log to a file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-s[STRING]: string to print [\"\"]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-t        : trace information [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
}

bool
do_process_arguments (int argc_in,
                      ACE_TCHAR** argv_in, // cannot be const...
                      bool& logToFile_out,
                      std::string& output_out,
                      bool& traceInformation_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  // std::string path_root =
  //   Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
  //                                                     ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
  //                                                     false);

  // initialize results
  logToFile_out = false;
  output_out.clear ();
  traceInformation_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("ls:t"),
                               1,                         // skip command name
                               1,                         // report parsing errors
                               ACE_Get_Opt::PERMUTE_ARGS, // ordering
                               0);                        // for now, don't use long options

  int option = 0;
  while ((option = argument_parser ()) != EOF)
  {
    switch (option)
    {
      case 'l':
      {
        logToFile_out = true;
        break;
      }
      case 's':
      {
        output_out = ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
        break;
      }
      case 't':
      {
        traceInformation_out = true;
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
         const std::string& output_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

  // A4 width, height in points, from GhostView manual:
  //   http://www.gnu.org/software/gv/manual/html_node/Paper-Keywords-and-paper-size-in-points.html
  #define WIDTH  595
  #define HEIGHT 842

  // setup
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  char printerName[256];
  DWORD size = sizeof(printerName);
  if (!GetDefaultPrinterA (printerName, &size))
    return;
  HDC hdc = CreateDCA (ACE_TEXT_ALWAYS_CHAR ("WINSPOOL"), printerName, NULL, NULL);
  if (!hdc) return;

  DOCINFOA docInfo = { sizeof (DOCINFOA), ACE_TEXT_ALWAYS_CHAR ("Cairo Print Job"), NULL, NULL, 0 };
  if (StartDocA (hdc, &docInfo) <= 0)
  {
    DeleteDC (hdc);
    return;
  } // end IF
#else
  char* tmpfilename = ACE_OS::tempnam (NULL,
                                       ACE_TEXT_ALWAYS_CHAR ("common_"));
  ACE_ASSERT (tmpfilename);
#endif // ACE_WIN32 || ACE_WIN64
#if defined (CAIRO_SUPPORT)
  cairo_surface_t* surface =
#if defined (ACE_WIN32) || defined (ACE_WIN64)
    cairo_win32_printing_surface_create (hdc);
#else
    cairo_ps_surface_create (tmpfilename,
                             static_cast<double> (WIDTH), static_cast<double> (HEIGHT));
#endif // ACE_WIN32 || ACE_WIN64
  ACE_ASSERT (surface);
  cairo_t* context = cairo_create (surface);
  ACE_ASSERT (context);

#if defined (ACE_WIN32) || defined (ACE_WIN64)
  // Note: Win32 printing surfaces use device pixels (DPI), not 72 DPI points.
  // Scale Cairo coordinates so your 72-DPI PostScript layout matches physical size:
  double dpiX = GetDeviceCaps (hdc, LOGPIXELSX);
  double dpiY = GetDeviceCaps (hdc, LOGPIXELSY);
  cairo_scale (context, dpiX / 72.0, dpiY / 72.0);

  StartPage (hdc);
#endif // ACE_WIN32 || ACE_WIN64

  // draw some text
  cairo_select_font_face (context,
                          ACE_TEXT_ALWAYS_CHAR ("Arial Black"),
                          CAIRO_FONT_SLANT_NORMAL,
                          CAIRO_FONT_WEIGHT_NORMAL);
  cairo_set_font_size (context,
                       30.0);
  cairo_move_to (context,
                 WIDTH / 2.0, HEIGHT / 2.0);
  cairo_show_text (context,
                   output_in.c_str ()); // the text

  // draw a dotted box
  const double pattern[] = {15.0, 10.0};
  cairo_set_dash (context,
                  pattern, 2, 0.0);
  cairo_set_line_width (context,
                        5.0);
  cairo_rectangle (context,
                   WIDTH * 0.33, HEIGHT * 0.33, WIDTH * 0.5, WIDTH * 0.5);
  cairo_stroke (context);
  cairo_show_page (context);

#if defined (ACE_WIN32) || defined (ACE_WIN64)
  EndPage (hdc);
#endif // ACE_WIN32 || ACE_WIN64

  // finish up
  cairo_destroy (context);
  cairo_surface_flush (surface);
  cairo_surface_destroy (surface);
#endif // CAIRO_SUPPORT

  // print
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  EndDoc (hdc);
  DeleteDC (hdc);
#else
#if defined (CUPS_SUPPORTED)
  const char* name_p = cupsGetDefault ();
  ACE_ASSERT (name_p);

  cups_option_t* options_p = NULL;
  int num_options = cupsAddOption (ACE_TEXT_ALWAYS_CHAR ("media"), ACE_TEXT_ALWAYS_CHAR ("A4"),
                                   0,
                                   &options_p);
  int job_id = cupsPrintFile (name_p,
                              tmpfilename,
                              ACE_TEXT_ALWAYS_CHAR ("cairo PS"),
                              num_options, options_p);

  // clean up
  cupsFreeOptions (num_options, options_p);
#endif // CUPS_SUPPORTED

  // clean up
  unlink (tmpfilename);
#endif // ACE_WIN32 || ACE_WIN64
}

int
ACE_TMAIN (int argc_in,
           ACE_TCHAR* argv_in[])
{
  COMMON_TRACE (ACE_TEXT ("::main"));

  int result = EXIT_FAILURE, result_2 = -1;

  // step0: initialize
  // *PORTABILITY*: on Windows, initialize ACE
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  result_2 = ACE::init ();
  if (result_2 == -1)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE::init(): \"%m\", aborting\n")));
    return EXIT_FAILURE;
  } // end IF
#endif // ACE_WIN32 || ACE_WIN64
  ACE_Profile_Timer process_profile;
  process_profile.start ();

#if defined (ACE_WIN32) || defined (ACE_WIN64)
  Common_Tools::initialize (false,  // COM ?
                            false); // RNG ?
#else
  Common_Tools::initialize (false); // RNG ?
#endif // ACE_WIN32 || ACE_WIN64
  Common_File_Tools::initialize (ACE_TEXT_ALWAYS_CHAR (argv_in[0]));

  ACE_High_Res_Timer timer;
  ACE_Time_Value working_time;
  ACE_Profile_Timer::ACE_Elapsed_Time elapsed_time;
  ACE_Profile_Timer::Rusage elapsed_rusage;
  ACE_Time_Value user_time, system_time;

  // step1a set defaults
  bool log_to_file = false;
  std::string output_string;
  bool trace_information = false;
  std::string log_file_name;

  // step1b: parse/process/validate configuration
  if (!do_process_arguments (argc_in,
                             argv_in,
                             log_to_file,
                             output_string,
                             trace_information))
  {
    do_print_usage (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    goto clean;
  } // end IF

  // step1c: initialize logging and/or tracing
  if (log_to_file)
    log_file_name = Common_Log_Tools::getLogFilename (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));
  if (!Common_Log_Tools::initialize (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)), // program name
                                     log_file_name,              // log file name
                                     false,                      // log to syslog ?
                                     false,                      // trace messages ?
                                     trace_information,          // debug messages ?
                                     NULL))                      // logger ?
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to Common_Log_Tools::initialize(), aborting\n")));

    goto clean;
  } // end IF

  timer.start ();
  // step2: do actual work
  do_work (argc_in,
           argv_in,
           output_string);
  timer.stop ();

  // debug info
  timer.elapsed_time (working_time);
  ACE_DEBUG ((LM_INFO,
              ACE_TEXT ("total working time (h:m:s.us): \"%s\"\n"),
              ACE_TEXT (Common_Timer_Tools::periodToString (working_time).c_str ())));

  // step3: shut down
  process_profile.stop ();

  elapsed_time.real_time = 0.0;
  elapsed_time.user_time = 0.0;
  elapsed_time.system_time = 0.0;
  result_2 = process_profile.elapsed_time (elapsed_time);
  if (result_2 == -1)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE_Profile_Timer::elapsed_time: \"%m\", aborting\n")));

    goto clean;
  } // end IF
  ACE_OS::memset (&elapsed_rusage, 0, sizeof (ACE_Profile_Timer::Rusage));
  process_profile.elapsed_rusage (elapsed_rusage);
  user_time.set (elapsed_rusage.ru_utime);
  system_time.set (elapsed_rusage.ru_stime);
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT (" --> Process Profile <--\nreal time = %A seconds\nuser time = %A seconds\nsystem time = %A seconds\n --> Resource Usage <--\nuser time used: %s\nsystem time used: %s\n"),
              elapsed_time.real_time,
              elapsed_time.user_time,
              elapsed_time.system_time,
              ACE_TEXT (Common_Timer_Tools::periodToString (user_time).c_str ()),
              ACE_TEXT (Common_Timer_Tools::periodToString (system_time).c_str ())));
#else
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT (" --> Process Profile <--\nreal time = %A seconds\nuser time = %A seconds\nsystem time = %A seconds\n --> Resource Usage <--\nuser time used: %s\nsystem time used: %s\nmaximum resident set size = %d\nintegral shared memory size = %d\nintegral unshared data size = %d\nintegral unshared stack size = %d\npage reclaims = %d\npage faults = %d\nswaps = %d\nblock input operations = %d\nblock output operations = %d\nmessages sent = %d\nmessages received = %d\nsignals received = %d\nvoluntary context switches = %d\ninvoluntary context switches = %d\n"),
              elapsed_time.real_time,
              elapsed_time.user_time,
              elapsed_time.system_time,
              ACE_TEXT (Common_Timer_Tools::periodToString (user_time).c_str ()),
              ACE_TEXT (Common_Timer_Tools::periodToString (system_time).c_str ()),
              elapsed_rusage.ru_maxrss,
              elapsed_rusage.ru_ixrss,
              elapsed_rusage.ru_idrss,
              elapsed_rusage.ru_isrss,
              elapsed_rusage.ru_minflt,
              elapsed_rusage.ru_majflt,
              elapsed_rusage.ru_nswap,
              elapsed_rusage.ru_inblock,
              elapsed_rusage.ru_oublock,
              elapsed_rusage.ru_msgsnd,
              elapsed_rusage.ru_msgrcv,
              elapsed_rusage.ru_nsignals,
              elapsed_rusage.ru_nvcsw,
              elapsed_rusage.ru_nivcsw));
#endif // ACE_WIN32 || ACE_WIN64

  result = EXIT_SUCCESS;

clean:
  Common_Log_Tools::finalize ();

  // *PORTABILITY*: on Windows, finalize ACE
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  result_2 = ACE::fini ();
  if (result_2 == -1)
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE::fini(): \"%m\", continuing\n")));
#endif // ACE_WIN32 || ACE_WIN64

  return result;
}
