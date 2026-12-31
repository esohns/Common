#include "stdafx.h"

#if defined (TESSERACT_SUPPORT)
#if defined (HAVE_CONFIG_H)
#define RESET_CONFIG_H
#endif // HAVE_CONFIG_H
#undef HAVE_CONFIG_H
#include "tesseract/baseapi.h"
#include "tesseract/renderer.h"
#if defined (RESET_CONFIG_H)
#define HAVE_CONFIG_H 1
#undef RESET_CONFIG_H
#endif // RESET_CONFIG_H
#if defined (ACE_WIN32) || defined (ACE_WIN64)
#include "allheaders.h"
#else
#include "leptonica/allheaders.h"
#endif // ACE_WIN32 || ACE_WIN64
#endif // TESSERACT_SUPPORT

#include <cstdio>
#include <iostream>
#include <string>

#include "ace/ACE.h"
#include "ace/Get_Opt.h"
#include "ace/High_Res_Timer.h"
#if defined (ACE_WIN32) || defined (ACE_WIN64)
#include "ace/Init_ACE.h"
#endif // ACE_WIN32 || ACE_WIN64
#include "ace/OS.h"
#include "ace/Profile_Timer.h"
#include "ace/Time_Value.h"

#if defined (HAVE_CONFIG_H)
#include "Common_config.h"
#endif // HAVE_CONFIG_H

#include "common_file_tools.h"
#include "common_string_tools.h"
#include "common_tools.h"

#include "common_timer_tools.h"

#include "common_log_tools.h"

#define TEST_I_SOURCE_FILE_NAME           "eurotext.png"
#define TEST_I_TARGET_FILE_NAME_BASE      "output"
#define TEST_I_TESSERACT_DEFAULT_LANGUAGE "eng"
#define TEST_I_TESSERACT_ENV_DATA_PREFIX  "TESSDATA_PREFIX"

void
do_print_usage (const std::string& programName_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_print_usage"));

  // enable verbatim boolean output
  std::cout.setf (std::ios::boolalpha);

  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
                                                      false);

  std::cout << ACE_TEXT_ALWAYS_CHAR ("usage: ")
            << programName_in
            << ACE_TEXT_ALWAYS_CHAR (" [OPTIONS]")
            << std::endl
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("currently available options:")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-a [STRING]: language [")
#if defined (TESSERACT_SUPPORT)
            << ACE_TEXT_ALWAYS_CHAR (TEST_I_TESSERACT_DEFAULT_LANGUAGE)
#else
            << ACE_TEXT_ALWAYS_CHAR ("")
#endif // TESSERACT_SUPPORT
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  char* env_p = NULL;
#if defined (TESSERACT_SUPPORT)
  env_p =
    ACE_OS::getenv (ACE_TEXT_ALWAYS_CHAR (TEST_I_TESSERACT_ENV_DATA_PREFIX));
#endif // TESSERACT_SUPPORT
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-d [PATH]  : data directory [")
            << (env_p ? env_p : ACE_TEXT_ALWAYS_CHAR (""))
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::string source_file_path = path_root;
  source_file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  source_file_path += ACE_TEXT_ALWAYS_CHAR (TEST_I_SOURCE_FILE_NAME);
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-f [PATH]  : source image file [")
            << source_file_path
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l         : log to a file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-p         : make a PDF [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-t         : trace information [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-v         : print version information and exit [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
}

bool
do_process_arguments (int argc_in,
                      ACE_TCHAR** argv_in, // cannot be const...
                      std::string& language_out,
                      std::string& dataPath_out,
                      std::string& sourceFilePath_out,
                      bool& logToFile_out,
                      bool& makePdf_out,
                      bool& traceInformation_out,
                      bool& printVersionAndExit_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
                                                      false);

  // initialize results
  language_out.clear ();
#if defined (TESSERACT_SUPPORT)
  language_out = ACE_TEXT_ALWAYS_CHAR (TEST_I_TESSERACT_DEFAULT_LANGUAGE);
#endif // TESSERACT_SUPPORT
  dataPath_out.clear ();
  char* env_p = NULL;
#if defined (TESSERACT_SUPPORT)
  env_p =
    ACE_OS::getenv (ACE_TEXT_ALWAYS_CHAR (TEST_I_TESSERACT_ENV_DATA_PREFIX));
  dataPath_out = (env_p ? env_p : ACE_TEXT_ALWAYS_CHAR (""));
#endif // TESSERACT_SUPPORT
  sourceFilePath_out = path_root;
  sourceFilePath_out += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  sourceFilePath_out += ACE_TEXT_ALWAYS_CHAR (TEST_I_SOURCE_FILE_NAME);
  logToFile_out = false;
  makePdf_out = false;
  traceInformation_out = false;
  printVersionAndExit_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("a:d:f:lptv"),
                               1,                         // skip command name
                               1,                         // report parsing errors
                               ACE_Get_Opt::PERMUTE_ARGS, // ordering
                               0);                        // for now, don't use long options

  int option = 0;
  while ((option = argument_parser ()) != EOF)
  {
    switch (option)
    {
      case 'a':
      {
        language_out = ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
        break;
      }
      case 'd':
      {
        dataPath_out = ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
        break;
      }
      case 'f':
      {
        sourceFilePath_out =
          ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
        break;
      }
      case 'l':
      {
        logToFile_out = true;
        break;
      }
      case 'p':
      {
        makePdf_out = true;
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
do_work (const std::string& language_in,
         const std::string& dataPath_in,
         bool makePdf_in,
         const std::string& sourceFilePath_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

  tesseract::TessBaseAPI* api_p = new tesseract::TessBaseAPI ();
  ACE_ASSERT (api_p);

  int result = api_p->Init (dataPath_in.empty () ? NULL : dataPath_in.c_str (),
                            language_in.c_str ()); 
  if (result)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to tesseract::TessBaseAPI::Init(), returning\n")));
    return;
  } // end IF

  tesseract::TessPDFRenderer* renderer_p = NULL;
  bool result_2;
  if (!makePdf_in)
    goto continue_;

  renderer_p =
    new tesseract::TessPDFRenderer (ACE_TEXT_ALWAYS_CHAR (TEST_I_TARGET_FILE_NAME_BASE),
                                    api_p->GetDatapath (),
                                    false);
  ACE_ASSERT (renderer_p);
  if (!renderer_p->happy ())
  { // *NOTE*: check if "pdf.ttf" exists in tessdata
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to initialize PDF renderer (), returning\n")));
    goto clean;
  } // end IF

  result_2 = api_p->ProcessPages (sourceFilePath_in.c_str (),
                                  NULL,
                                  0,
                                  renderer_p);
  if (!result_2)
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to tesseract::TessBaseAPI::ProcessPages(), returning\n")));

  goto clean;

continue_:
  Pix* image_p = pixRead (sourceFilePath_in.c_str ());
  if (!image_p)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to pixRead(\"%s\"), returning\n"),
                ACE_TEXT (sourceFilePath_in.c_str ())));
    api_p->End ();
    delete api_p;
    return;
  } // end IF

  api_p->SetImage (image_p);
  pixDestroy (&image_p);

  char* text_p = api_p->GetUTF8Text ();
  if (text_p)
    ACE_DEBUG ((LM_INFO,
                ACE_TEXT ("OCR output: \"%s\"\n"),
                ACE_TEXT (text_p)));
  delete [] text_p;

clean:
  // clean up
  api_p->End ();
  delete api_p;
}

COMMON_DEFINE_PRINTVERSION_FUNCTION (do_print_version, COMMON_MAKE_VERSION_STRING_VARIABLE (programName_in, ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_VERSION_FULL), version_string), version_string)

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
  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
                                                      false);

  std::string language_string;
#if defined (TESSERACT_SUPPORT)
  language_string = ACE_TEXT_ALWAYS_CHAR (TEST_I_TESSERACT_DEFAULT_LANGUAGE);
#endif // TESSERACT_SUPPORT
  std::string data_path;
  char* env_p = NULL;
#if defined (TESSERACT_SUPPORT)
  env_p =
    ACE_OS::getenv (ACE_TEXT_ALWAYS_CHAR (TEST_I_TESSERACT_ENV_DATA_PREFIX));
  data_path = (env_p ? env_p : ACE_TEXT_ALWAYS_CHAR (""));
#endif // TESSERACT_SUPPORT
  std::string source_file_path = path_root;
  source_file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  source_file_path += ACE_TEXT_ALWAYS_CHAR (TEST_I_SOURCE_FILE_NAME);
  bool log_to_file = false;
  bool make_pdf = false;
  bool trace_information = false;
  bool print_version_and_exit = false;
  std::string log_file_name;

  // step1b: parse/process/validate configuration
  if (!do_process_arguments (argc_in,
                             argv_in,
                             language_string,
                             data_path,
                             source_file_path,
                             log_to_file,
                             make_pdf,
                             trace_information,
                             print_version_and_exit))
  {
    do_print_usage (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    goto clean;
  } // end IF
  if (!Common_File_Tools::isReadable (source_file_path))
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("invalid argument(s), aborting\n")));

    do_print_usage (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    goto clean;
  } // end IF

  // step1c: initialize logging and/or tracing
  if (log_to_file)
    log_file_name = Common_Log_Tools::getLogFilename (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));
  if (!Common_Log_Tools::initialize (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)), // program name
                                     log_file_name,                        // log file name
                                     false,                                // log to syslog ?
                                     false,                                // trace messages ?
                                     trace_information,                    // debug messages ?
                                     NULL))                                // logger ?
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to Common_Log_Tools::initialize(), aborting\n")));

    goto clean;
  } // end IF

  if (print_version_and_exit)
  {
    const char* version_p = tesseract::TessBaseAPI::Version ();
    ACE_ASSERT (version_p);
    std::cout << ACE_TEXT_ALWAYS_CHAR ("tesseract version: ")
              << version_p
              << std::endl;

    do_print_version (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    result = EXIT_SUCCESS;

    goto clean;
  } // end IF

  timer.start ();
  // step2: do actual work
  do_work (language_string,
           data_path,
           make_pdf,
           source_file_path);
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
  Common_Tools::finalize ();

  // *PORTABILITY*: on Windows, finalize ACE
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  result_2 = ACE::fini ();
  if (result_2 == -1)
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE::fini(): \"%m\", continuing\n")));
#endif // ACE_WIN32 || ACE_WIN64

  return result;
}
