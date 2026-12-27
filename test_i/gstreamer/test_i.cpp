#include "stdafx.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "gst/gst.h"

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
#include "common_string_tools.h"

#include "common_timer_tools.h"

#include "common_log_tools.h"

#define TEST_I_SOURCE_FILE_NAME "test.mp3"

//////////////////////////////////////////

gboolean
bus_call (GstBus*     bus,
          GstMessage* msg,
          gpointer    data)
{
  GMainLoop* loop = static_cast<GMainLoop*> (data);
  ACE_ASSERT (loop);

  switch (GST_MESSAGE_TYPE (msg))
  {
    case GST_MESSAGE_EOS:
    {
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT ("end of stream\n")));

      g_main_loop_quit (loop);
     
      break;
    }
    case GST_MESSAGE_ERROR:
    {
      gchar*  debug;
      GError* error;

      gst_message_parse_error (msg, &error, &debug);
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("error: \"%s\": \"%s\", aborting\n"),
                  ACE_TEXT (error->message),
                  ACE_TEXT (debug)));
      g_error_free (error);
      g_free (debug);

      g_main_loop_quit (loop);

      break;
    }
    default:
      break;
  } // end SWITCH

  return TRUE;
}

//void
//on_pad_added (GstElement* element,
//              GstPad*     pad,
//              gpointer    data)
//{
//  GstPad* sinkpad;
//  GstElement* decoder = (GstElement*)data;
//
//  ACE_DEBUG ((LM_INFO,
//              ACE_TEXT ("dynamic pad created, linking demuxer/decoder\n")));
//
//  sinkpad = gst_element_get_static_pad (decoder, ACE_TEXT_ALWAYS_CHAR ("sink"));
//
//  gst_pad_link (pad, sinkpad);
//
//  gst_object_unref (GST_OBJECT (sinkpad));
//}

//////////////////////////////////////////

enum Test_I_ModeType
{
  TEST_I_MODE_DEFAULT = 0,
  TEST_I_MODE_PLAY_MP3,
  ////////////////////////////////////////
  TEST_I_MODE_MAX,
  TEST_I_MODE_INVALID
};

void
do_print_usage (const std::string& programName_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_print_usage"));

  // enable verbatim boolean output
  std::cout.setf (std::ios::boolalpha);

  // std::string path_root = Common_File_Tools::getWorkingDirectory ();
    //Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
    //                                                  ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
    //                                                  false);

  std::cout << ACE_TEXT_ALWAYS_CHAR ("usage: ")
            << programName_in
            << ACE_TEXT_ALWAYS_CHAR (" [OPTIONS]")
            << std::endl
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("currently available options:")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-f [PATH]: source file")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l       : log to file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-m       : program mode [")
            << TEST_I_MODE_DEFAULT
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
                      enum Test_I_ModeType& mode_out,
                      bool& traceInformation_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  // std::string path_root = Common_File_Tools::getWorkingDirectory ();
    //Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
    //                                                  ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
    //                                                  false);

  // initialize results
  sourceFilePath_out.clear ();
  logToFile_out = false;
  mode_out = TEST_I_MODE_DEFAULT;
  traceInformation_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("f:lm:t"),
                               1,                         // skip command name
                               1,                         // report parsing errors
                               ACE_Get_Opt::PERMUTE_ARGS, // ordering
                               0);                        // for now, don't use long options

  int option = 0;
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
      case 'm':
      {
        std::istringstream converter (ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ()),
                                      std::ios_base::in);
        int i = 0;
        converter >> i;
        mode_out = static_cast<enum Test_I_ModeType> (i);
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
         const std::string& sourceFilePath_in,
         enum Test_I_ModeType mode_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

  switch (mode_in)
  {
    case TEST_I_MODE_DEFAULT:
    { // *TODO*
      break;
    }
    case TEST_I_MODE_PLAY_MP3:
    {
      GMainLoop* loop;

      GstElement* pipeline, *source, *demuxer, *decoder, *audio_convert, *resample, *audio_sink;
      GstElement* tee, *audio_queue, *vis_queue, *audio_convert_2, *resample_2, *visualizer, *video_caps, *video_convert, *video_sink;

      GstClock* system_clock;

      GstCaps* caps;

      GstPad* tee_audio_pad, *tee_vis_pad;
      GstPad* queue_audio_pad, *queue_vis_pad;

      GstBus* bus;
      guint bus_watch_id;

      gboolean result;
      GstStateChangeReturn result_2;

      loop = g_main_loop_new (NULL, FALSE);
      ACE_ASSERT (loop);

      /* create elements */
      pipeline =
        gst_pipeline_new (ACE_TEXT_ALWAYS_CHAR ("mp3 audio player"));

      source =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("filesrc"), ACE_TEXT_ALWAYS_CHAR ("source"));
      demuxer =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("mpegaudioparse"), ACE_TEXT_ALWAYS_CHAR ("demuxer"));
      decoder =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("mpg123audiodec"), ACE_TEXT_ALWAYS_CHAR ("decoder"));
      audio_convert =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("audioconvert"),   ACE_TEXT_ALWAYS_CHAR ("audioconv"));
      resample =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("audioresample"),  ACE_TEXT_ALWAYS_CHAR ("resample"));
      audio_convert_2 =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("audioconvert"),   ACE_TEXT_ALWAYS_CHAR ("audioconv_2"));
      resample_2 =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("audioresample"),  ACE_TEXT_ALWAYS_CHAR ("resample_2"));
      audio_sink =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("autoaudiosink"),  ACE_TEXT_ALWAYS_CHAR ("audiosink"));

      tee =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("tee"), ACE_TEXT_ALWAYS_CHAR ("tee"));
      audio_queue =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("queue"), ACE_TEXT_ALWAYS_CHAR ("audio_queue"));
      vis_queue =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("queue"), ACE_TEXT_ALWAYS_CHAR ("vis_queue"));
      visualizer =
        // gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("goom"), ACE_TEXT_ALWAYS_CHAR ("visualizer"));
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("spectrascope"), ACE_TEXT_ALWAYS_CHAR ("visualizer"));
      video_caps =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("capsfilter"), ACE_TEXT_ALWAYS_CHAR ("videocaps"));
      video_convert =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("videoconvert"), ACE_TEXT_ALWAYS_CHAR ("videoconv"));
      video_sink =
        gst_element_factory_make (ACE_TEXT_ALWAYS_CHAR ("autovideosink"), ACE_TEXT_ALWAYS_CHAR ("videosink"));

      if (!pipeline || !source || !demuxer || !decoder || !audio_convert || !resample || !audio_sink ||
          !tee || !audio_queue || !vis_queue || !audio_convert_2 || !resample_2 || !visualizer || !video_caps || !video_convert || !video_sink)
      {
        ACE_DEBUG ((LM_ERROR,
                    ACE_TEXT ("failed to create filter element, returning\n")));
        return;
      } // end IF

      /* set up the pipeline */
      system_clock = gst_system_clock_obtain ();
      ACE_ASSERT (system_clock);
      gst_pipeline_use_clock (GST_PIPELINE (pipeline), system_clock);
      gst_object_unref (system_clock); system_clock = NULL;

      /* set the input filename to the source element */
      g_object_set (G_OBJECT (source),
                    ACE_TEXT_ALWAYS_CHAR ("location"), sourceFilePath_in.c_str (),
                    NULL);
      //g_object_set (G_OBJECT (video_sink),
      //              ACE_TEXT_ALWAYS_CHAR ("sync"), FALSE,
      //              NULL);

      /* add a message handler */
      bus = gst_pipeline_get_bus (GST_PIPELINE (pipeline));
      ACE_ASSERT (bus);
      bus_watch_id = gst_bus_add_watch (bus, bus_call, loop);
      gst_object_unref (bus); bus = NULL;

      // configure video output
      // *IMPORTANT NOTE*: goom will not work without this
      caps =
        gst_caps_from_string (ACE_TEXT_ALWAYS_CHAR ("video/x-raw,width=320,height=240,framerate=30/1"));
      ACE_ASSERT (caps);
      g_object_set (G_OBJECT (video_caps),
                    ACE_TEXT_ALWAYS_CHAR ("caps"), caps,
                    NULL);
      gst_caps_unref (caps);

      /* add all elements into the pipeline */
      //gst_bin_add_many (GST_BIN (pipeline),
      //                  source, demuxer, decoder, audio_convert, resample, audio_sink,
      //                  NULL);
      gst_bin_add_many (GST_BIN (pipeline),
                        source, demuxer, decoder, tee,
                        audio_queue, audio_convert, resample, audio_sink,
                        vis_queue, audio_convert_2, resample_2, visualizer, video_caps, video_convert, video_sink,
                        NULL);

      /* link the elements together */
      result = gst_element_link (source, demuxer);
      ACE_ASSERT (result);
      /* note that the demuxer will be linked to the decoder dynamically.
         The reason is that Ogg may contain various streams (for example
         audio and video). The source pad(s) will be created at run time,
         by the demuxer when it detects the amount and nature of streams.
         Therefore we connect a callback function which will be executed
         when the "pad-added" is emitted.*/
      //g_signal_connect (demuxer, "pad-added", G_CALLBACK (on_pad_added), decoder);

      //result =
      //  gst_element_link_many (demuxer, decoder, audio_convert, resample, audio_sink,
      //                         NULL);
      //ACE_ASSERT (result);

      result = gst_element_link_many (demuxer, decoder, tee,
                                      NULL);
      ACE_ASSERT (result);
      result =
        gst_element_link_many (audio_queue, audio_convert, resample, audio_sink,
                               NULL);
      ACE_ASSERT (result);
      result =
        gst_element_link_many (vis_queue, audio_convert_2, resample_2, visualizer, video_caps, video_convert, video_sink,
                               NULL);
      ACE_ASSERT (result);

      /* request and link tee pads to both queues */
      tee_audio_pad =
        gst_element_request_pad_simple (tee, ACE_TEXT_ALWAYS_CHAR ("src_%u"));
      queue_audio_pad =
        gst_element_get_static_pad (audio_queue, ACE_TEXT_ALWAYS_CHAR ("sink"));
      tee_vis_pad =
        gst_element_request_pad_simple (tee, ACE_TEXT_ALWAYS_CHAR ("src_%u"));
      queue_vis_pad =
        gst_element_get_static_pad (vis_queue, ACE_TEXT_ALWAYS_CHAR ("sink"));

      if (gst_pad_link (tee_audio_pad, queue_audio_pad) != GST_PAD_LINK_OK ||
          gst_pad_link (tee_vis_pad, queue_vis_pad) != GST_PAD_LINK_OK)
      {
        ACE_DEBUG ((LM_ERROR,
                    ACE_TEXT ("failed to link tee element, returning\n")));
        goto clean;
      } // end IF
      gst_object_unref (GST_OBJECT (queue_audio_pad)); queue_audio_pad = NULL;
      gst_object_unref (GST_OBJECT (queue_vis_pad)); queue_vis_pad = NULL;

      /* set the pipeline to "playing" state*/
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT ("now playing \"%s\"\n"),
                  ACE_TEXT (sourceFilePath_in.c_str ())));
      result_2 = gst_element_set_state (pipeline, GST_STATE_PLAYING);
      ACE_ASSERT (result_2 != GST_STATE_CHANGE_FAILURE);

      /* iterate */
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT ("running...\n")));
      g_main_loop_run (loop);

      /* out of the main loop, clean up nicely */
      ACE_DEBUG ((LM_INFO,
                  ACE_TEXT ("running...DONE\n")));
      gst_element_set_state (pipeline, GST_STATE_NULL);

clean:
      // clean up
      gst_element_release_request_pad (tee, tee_audio_pad);
      gst_element_release_request_pad (tee, tee_vis_pad);
      gst_object_unref (GST_OBJECT (tee_audio_pad));
      gst_object_unref (GST_OBJECT (tee_vis_pad));
      gst_object_unref (GST_OBJECT (pipeline));
      g_source_remove (bus_watch_id);
      g_main_loop_unref (loop);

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
}

int
ACE_TMAIN (int argc_in,
           ACE_TCHAR* argv_in[])
{
  COMMON_TRACE (ACE_TEXT ("::main"));

  int result = EXIT_FAILURE, result_2 = -1;

  // step0: initialize
  gst_init (&argc_in, &argv_in);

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

//  Common_Tools::initialize ();
  Common_File_Tools::initialize (ACE_TEXT_ALWAYS_CHAR (argv_in[0]));

  ACE_High_Res_Timer timer;
  ACE_Time_Value working_time;
  ACE_Profile_Timer::ACE_Elapsed_Time elapsed_time;
  ACE_Profile_Timer::Rusage elapsed_rusage;
  ACE_Time_Value user_time, system_time;

  // step1a set defaults
  // std::string path_root = Common_File_Tools::getWorkingDirectory ();
    //Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
    //                                                  ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
    //                                                  false);
  std::string source_file_path;
  bool log_to_file = false;
  enum Test_I_ModeType mode_type_e = TEST_I_MODE_DEFAULT;
  bool trace_information = false;
  std::string log_file_name;

  // step1b: parse/process/validate configuration
  if (!do_process_arguments (argc_in,
                             argv_in,
                             source_file_path,
                             log_to_file,
                             mode_type_e,
                             trace_information))
  {
    do_print_usage (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    goto clean;
  } // end IF
  if ((mode_type_e == TEST_I_MODE_PLAY_MP3) && !Common_File_Tools::isReadable (source_file_path))
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("invalid argument(s) (was: \"%s\"), aborting\n"),
                ACE_TEXT (source_file_path.c_str ())));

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
           source_file_path,
           mode_type_e);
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

  gst_deinit ();

  return result;
}
