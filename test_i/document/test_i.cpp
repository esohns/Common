#include "stdafx.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#if defined (LIBREOFFICE_SUPPORT)
#define LOK_USE_UNSTABLE_API
#include "LibreOfficeKit/LibreOfficeKit.hxx"
#endif // LIBREOFFICE_SUPPORT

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
#include "common_tools.h"

#include "common_log_tools.h"

#include "common_timer_tools.h"

#define TEST_I_SOURCE_FILE_NAME "example.odt"
#define TEST_I_OUTPUT_FILE_NAME "output.ppm"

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
  std::string file_path = path_root;
  file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  file_path += ACE_TEXT_ALWAYS_CHAR (TEST_I_SOURCE_FILE_NAME);
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-f [PATH]: source ODT file [")
            << file_path
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l       : log to a file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  file_path = Common_File_Tools::getTempDirectory ();
  file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  file_path += ACE_TEXT_ALWAYS_CHAR (TEST_I_OUTPUT_FILE_NAME);
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-o [PATH]: output PPM file [")
            << file_path
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-t       : trace information [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
}

bool
do_process_arguments (int argc_in,
                      ACE_TCHAR** argv_in, // cannot be const...
                      std::string& sourceFilePath_out,
                      bool& logToFile_out,
                      std::string& outputFilePath_out,
                      bool& traceInformation_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
                                                      false);

  // initialize results
  sourceFilePath_out = path_root;
  sourceFilePath_out += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  sourceFilePath_out += ACE_TEXT_ALWAYS_CHAR (TEST_I_SOURCE_FILE_NAME);
  logToFile_out = false;
  outputFilePath_out = Common_File_Tools::getTempDirectory ();
  outputFilePath_out += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  outputFilePath_out += ACE_TEXT_ALWAYS_CHAR (TEST_I_OUTPUT_FILE_NAME);
  traceInformation_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("f:lo:t"),
                               1,                         // skip command name
                               1,                         // report parsing errors
                               ACE_Get_Opt::PERMUTE_ARGS, // ordering
                               0);                        // for now, don't use long options

  int option = 0;
  std::stringstream converter;
  while ((option = argument_parser ()) != EOF)
  {
    switch (option)
    {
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
      case 'o':
      {
        outputFilePath_out =
          ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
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

std::string
filePathToUrl (const std::string& path_in)
{
  static const char hex[] = "0123456789ABCDEF";
  std::string result = ACE_TEXT_ALWAYS_CHAR ("file:///");
  for (unsigned char character : path_in)
  {
    if (character == '\\')
      result += ACE_TEXT_ALWAYS_CHAR ("/");
    else if ((character >= 'a' && character <= 'z') ||
             (character >= 'A' && character <= 'Z') ||
             (character >= '0' && character <= '9') ||
             character == '/' || character == ':' || character == '-' ||
             character == '_' || character == '.' || character == '~')
      result += static_cast<char> (character);
    else
    {
      result += ACE_TEXT_ALWAYS_CHAR ("%");
      result += hex[character >> 4];
      result += hex[character & 0x0F];
    } // end ELSE
  } // end FOR

  return result;
}

bool
createLightLibreOfficeProfile (std::string& profileUrl_out)
{
  std::string profile_directory = Common_File_Tools::getTempDirectory ();
  profile_directory += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  profile_directory += ACE_TEXT_ALWAYS_CHAR ("test_i_lok_profile");
  if (!Common_File_Tools::createDirectory (profile_directory))
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to create LibreOffice profile directory: \"%s\"\n"),
                ACE_TEXT (profile_directory.c_str ())));
    return false;
  } // end IF

  std::string registry_path = profile_directory;
  registry_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  registry_path += ACE_TEXT_ALWAYS_CHAR ("registrymodifications.xcu");
  std::ofstream registry_file (registry_path.c_str (), std::ios::trunc);
  if (!registry_file.is_open ())
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to create LibreOffice profile settings: \"%s\"\n"),
                ACE_TEXT (registry_path.c_str ())));
    return false;
  } // end IF
  registry_file << ACE_TEXT_ALWAYS_CHAR ("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n")
                << ACE_TEXT_ALWAYS_CHAR ("<oor:items xmlns:oor=\"http://openoffice.org/2001/registry\" xmlns:xs=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">\n")
                << ACE_TEXT_ALWAYS_CHAR ("<item oor:path=\"/org.openoffice.Office.Common/Appearance\"><prop oor:name=\"ApplicationAppearance\" oor:op=\"fuse\"><value>1</value></prop><prop oor:name=\"UseOnlyWhiteDocBackground\" oor:op=\"fuse\"><value>true</value></prop></item>\n")
                << ACE_TEXT_ALWAYS_CHAR ("</oor:items>\n");
  registry_file.close ();
  if (!registry_file.good ())
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to write LibreOffice profile settings: \"%s\"\n"),
                ACE_TEXT (registry_path.c_str ())));
    return false;
  } // end IF

  profileUrl_out = filePathToUrl (profile_directory);
  return true;
}

void
do_work (const std::string& sourceFilePath_in,
         const std::string& outputFilePath_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

#if defined (LIBREOFFICE_SUPPORT)
  std::string lo_program_path;
#if defined (ACE_LINUX)
#if defined (IS_FEDORA_LINUX)
  lo_program_path = ACE_TEXT_ALWAYS_CHAR ("/usr/lib64/libreoffice/program");
#elif defined (IS_UBUNTU_LINUX)
  lo_program_path = ACE_TEXT_ALWAYS_CHAR ("/usr/lib/libreoffice/program");
#else
  lo_program_path = ACE_TEXT_ALWAYS_CHAR ("/usr/lib/libreoffice/program");
#endif // IS_FEDORA_LINUX | IS_UBUNTU_LINUX |
#elif defined (ACE_WIN32) || defined (ACE_WIN64)
  char* oo_sdk_path_p = ACE_OS::getenv (ACE_TEXT_ALWAYS_CHAR ("OO_SDK_HOME"));
  if (!oo_sdk_path_p)
  {
    oo_sdk_path_p =
      ACE_TEXT_ALWAYS_CHAR ("C:\\Program Files\\LibreOffice\\sdk");
    ACE_DEBUG ((LM_WARNING,
                ACE_TEXT ("LibreOffice SDK path not found, falling back to \"%s\"\n"),
                ACE_TEXT (oo_sdk_path_p)));
  } // end IF
  lo_program_path = oo_sdk_path_p;
  lo_program_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  lo_program_path += ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_PARENT_SUBDIRECTORY);
  lo_program_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  lo_program_path += ACE_TEXT_ALWAYS_CHAR ("program");
#else
#error not implemented, aborting
#endif // platform

  std::string lo_profile_url;
  if (!createLightLibreOfficeProfile (lo_profile_url))
    return;

  lok::Office* office_p = lok::lok_cpp_init (lo_program_path.c_str (),
                                             lo_profile_url.c_str ());
  if (unlikely (!office_p))
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to initialize LibreOfficeKit, returning\n")));
    return;
  } // end IF

  std::string source_file_url =
    ACE_TEXT_ALWAYS_CHAR ("file:///") + sourceFilePath_in;
  lok::Document* document_p =
    office_p->documentLoad (source_file_url.c_str (),
                            NULL);
  if (unlikely (!document_p))
  {
    char* error_p = office_p->getError ();
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to load document (was: \"%s\"): \"%s\", returning\n"),
                ACE_TEXT (sourceFilePath_in.c_str ()),
                ACE_TEXT (error_p)));
    office_p->freeError (error_p);
    delete office_p;
    return;
  } // end IF
  document_p->initializeForRendering (ACE_TEXT_ALWAYS_CHAR ("{\".uno:ChangeTheme\":{\"type\":\"string\",\"value\":\"Light\"}}"));

  // twips (20th of a point, or: 1" = 1440 twips
  long docWidthTwips = 0, docHeightTwips = 0;
  document_p->getDocumentSize (&docWidthTwips,
                               &docHeightTwips);
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("document size (twips): %dx%d\n"),
              docWidthTwips, docHeightTwips));

  // Render a 1024x768 pixel tile area from top-left (0,0)
  const int canvasWidth  = 1024;
  const int canvasHeight = 768;
  const int tilePosX     = 0;
  const int tilePosY     = 0;
  // const int tileWidth    = 4320; // 3 inches in twips
  // const int tileHeight   = 4320; // 3 inches in twips
  const int tileWidth    = docWidthTwips;
  const int tileHeight   = docHeightTwips;

  // Render the tile into a buffer
  std::vector<unsigned char> buffer_a (canvasWidth * canvasHeight * 4, 0);
  document_p->paintTile (buffer_a.data (),
                         canvasWidth, canvasHeight,
                         tilePosX, tilePosY,
                         tileWidth, tileHeight);

  // Save buffer to a simple binary PPM (RGB) file to verify output
  std::ofstream out_file (outputFilePath_in,
                          std::ios::binary);
  ACE_ASSERT (out_file.is_open ());
  out_file << ACE_TEXT_ALWAYS_CHAR ("P6\n")
           << canvasWidth
           << ACE_TEXT_ALWAYS_CHAR (" ")
           << canvasHeight
           << ACE_TEXT_ALWAYS_CHAR ("\n255\n");

  const int tileMode = document_p->getTileMode ();
  unsigned char rgb[3], c0, c1, c2;
  for (int i = 0; i < canvasWidth * canvasHeight; ++i)
  {
    c0 = buffer_a[i * 4 + 0];
    c1 = buffer_a[i * 4 + 1];
    c2 = buffer_a[i * 4 + 2];

    // LOK_TILEMODE_RGBA (0) or LOK_TILEMODE_BGRA (1)
    if (tileMode == LOK_TILEMODE_BGRA)
    {
      rgb[0] = c2; // R
      rgb[1] = c1; // G
      rgb[2] = c0; // B
    } // end IF
    else
    {
      rgb[0] = c0; // R
      rgb[1] = c1; // G
      rgb[2] = c2; // B
    } // end ELSE
    out_file.write (reinterpret_cast<char*> (rgb), 3);
    ACE_ASSERT (out_file.good ());
  } // end FOR
  ACE_DEBUG ((LM_DEBUG,
              ACE_TEXT ("wrote \"%s\" (%B bytes(s)\n"),
              ACE_TEXT (outputFilePath_in.c_str ()),
              out_file.tellp ()));
  out_file.close ();
  ACE_ASSERT (out_file.good ());

  delete document_p; document_p = NULL;
  delete office_p; office_p = NULL;
#endif // LIBREOFFICE_SUPPORT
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
  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
                                                      false);
  std::string source_file_path = path_root;
  source_file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  source_file_path += ACE_TEXT_ALWAYS_CHAR (TEST_I_SOURCE_FILE_NAME);
  bool log_to_file = false;
  std::string log_file_name;
  std::string output_file_path = Common_File_Tools::getTempDirectory ();
  output_file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  output_file_path += ACE_TEXT_ALWAYS_CHAR (TEST_I_OUTPUT_FILE_NAME);
  bool trace_information = false;

  // step1b: parse/process/validate configuration
  if (!do_process_arguments (argc_in,
                             argv_in,
                             source_file_path,
                             log_to_file,
                             output_file_path,
                             trace_information))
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
  do_work (source_file_path,
           output_file_path);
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
