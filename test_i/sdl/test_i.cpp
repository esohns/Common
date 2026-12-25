#include "stdafx.h"

#include "fftw3.h"

#define _SDL_main_h
#define SDL_main_h_
#include "SDL.h"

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

#include "common_sdl_tools.h"

#include "common_timer_tools.h"

#include "common_log_tools.h"

#define WIDTH       1024
#define HEIGHT      768
#define SAMPLE_RATE 44100
#define FFT_SIZE    2048
#define NUM_BINS    (FFT_SIZE / 2 + 1)

#define MIN_FREQ    20.0
#define MAX_FREQ    22050.0
#define MIN_DB      -90.0
#define MAX_DB      0.0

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
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-i       : acquire audio from stdin [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l       : log to a file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-t       : trace information [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-v       : print version information and exit [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-w       : apply Hann window to audio [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
}

bool
do_process_arguments (int argc_in,
                      ACE_TCHAR** argv_in, // cannot be const...
                      bool& readStdIn_out,
                      bool& logToFile_out,
                      bool& traceInformation_out,
                      bool& printVersionAndExit_out,
                      bool& applyHannWindow_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  // std::string path_root =
  //   Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
  //                                                     ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
  //                                                     false);

  // initialize results
  readStdIn_out = false;
  logToFile_out = false;
  traceInformation_out = false;
  printVersionAndExit_out = false;
  applyHannWindow_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("iltvw"),
                               1,                         // skip command name
                               1,                         // report parsing errors
                               ACE_Get_Opt::PERMUTE_ARGS, // ordering
                               0);                        // for now, don't use long options

  int option = 0;
  while ((option = argument_parser ()) != EOF)
  {
    switch (option)
    {
      case 'i':
      {
        readStdIn_out = true;
        break;
      }
      case 'l':
      {
        logToFile_out = true;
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
      case 'w':
      {
        applyHannWindow_out = true;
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

// Map Y pixel coordinate (bottom = MIN_FREQ, top = MAX_FREQ) to FFT bin index
int
y_to_bin (int y)
{
  double norm_y = 1.0 - ((double)y / (double)(HEIGHT - 1));
  double log_min = std::log10 (MIN_FREQ);
  double log_max = std::log10 (MAX_FREQ);
  double freq = std::pow (10.0, log_min + norm_y * (log_max - log_min));

  double bin_width = (double)SAMPLE_RATE / (double)FFT_SIZE;
  int bin = (int)(freq / bin_width);
  if (bin < 1)
    bin = 1;
  if (bin >= NUM_BINS)
    bin = NUM_BINS - 1;
  return bin;
}

// Convert normalized intensity [0.0, 1.0] to ARGB8888 heatmap color
ACE_UINT32
intensity_to_argb (double val)
{
  if (val < 0.0)
    val = 0.0;
  else if (val > 1.0)
    val = 1.0;

  ACE_UINT8 r = 0, g = 0, b = 0;

  if (val < 0.25)
  {
    // Black -> Deep Blue
    b = (ACE_UINT8)(val / 0.25 * 255);
  } // end IF
  else if (val < 0.5)
  {
    // Deep Blue -> Purple/Magenta
    double t = (val - 0.25) / 0.25;
    r = (ACE_UINT8)(t * 255);
    b = 255;
  } // end ELSE IF
  else if (val < 0.75)
  {
    // Magenta -> Orange/Red
    double t = (val - 0.5) / 0.25;
    r = 255;
    b = (ACE_UINT8)((1.0 - t) * 255);
    g = (ACE_UINT8)(t * 128);
  } // end ELSE IF
  else
  {
    // Orange -> Bright Yellow/White
    double t = (val - 0.75) / 0.25;
    r = 255;
    g = (ACE_UINT8)(128 + t * 127);
    b = (ACE_UINT8)(t * 255);
  } // end ELSE

  return (0xFF << 24) | (r << 16) | (g << 8) | b;
}

void
do_work (bool readStdIn_in,
         bool applyHannWindow_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

  if (SDL_Init (SDL_INIT_AUDIO | SDL_INIT_VIDEO) != 0)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to SDL_Init(SDL_INIT_AUDIO|SDL_INIT_VIDEO): \"%s\", returning\n"),
                ACE_TEXT (SDL_GetError ())));
    return;
  } // end IF

#if defined (SDL_USE)
#else
  struct SDL_AudioSpec capture_spec;
  SDL_AudioDeviceID capture_device = 0;
#endif // SDL_USE

  if (readStdIn_in)
    goto continue_;
#if defined (SDL_USE)
#else
  SDL_zero (capture_spec);
  capture_spec.freq = SAMPLE_RATE;
  capture_spec.format = AUDIO_S16SYS;
  capture_spec.channels = 1;
  capture_spec.samples = FFT_SIZE;
  capture_device = SDL_OpenAudioDevice (NULL,
                                        SDL_TRUE,
                                        &capture_spec,
                                        NULL,
                                        0);
  if (capture_device == 0)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to SDL_OpenAudioDevice(): \"%s\", returning\n"),
                ACE_TEXT (SDL_GetError ())));
    SDL_Quit ();
    return;
  } // end IF
  SDL_PauseAudioDevice (capture_device, 0);
#endif // SDL_USE

continue_:
  struct Common_SDL_VideoConfiguration sdl_video_configuration;
  sdl_video_configuration.screen_width = WIDTH;
  sdl_video_configuration.screen_height = HEIGHT;
  sdl_video_configuration.window_flags = SDL_WINDOW_SHOWN;
#if defined (SDL_USE)
  SDL_Surface* surface = NULL;
  if (!Common_SDL_Tools::initializeVideo (sdl_video_configuration,
                                          Common_File_Tools::executable.c_str (),
                                          surface,
                                          true))
#else
  sdl_video_configuration.video_flags = SDL_RENDERER_ACCELERATED;
  SDL_Window* window = NULL;
  SDL_Renderer* renderer = NULL;
  SDL_GLContext gl_context;
  if (!Common_SDL_Tools::initializeVideo (sdl_video_configuration,
                                          Common_File_Tools::executable.c_str (),
                                          window,
                                          renderer,
                                          gl_context,
                                          true))
#endif // SDL_USE
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to Common_SDL_Tools::initializeVideo(), returning\n")));
#if defined (SDL_USE)
#else
    if (!readStdIn_in)
    {
      SDL_PauseAudioDevice (capture_device, 1);
      SDL_CloseAudioDevice (capture_device);
    } // end IF
#endif // SDL_USE
    Common_SDL_Tools::finalizeVideo ();
    SDL_Quit ();
    return;
  } // end IF
#if defined (SDL_USE)
  // ACE_ASSERT (surface);
  // ACE_UINT32* pixels =
  //   reinterpret_cast<ACE_UINT32*> (ACE_OS::calloc (WIDTH * HEIGHT, sizeof (ACE_UINT32)));
  // ACE_ASSERT (pixels);
#else
  ACE_ASSERT (window && renderer);
  SDL_Texture* texture = SDL_CreateTexture (renderer,
                                            SDL_PIXELFORMAT_ARGB8888,
                                            SDL_TEXTUREACCESS_STREAMING,
                                            WIDTH, HEIGHT);
  ACE_ASSERT (texture);
#endif // SDL_USE

  // Precompute Y-to-FFT-bin lookup table for fast rendering
  int y_bin_map[HEIGHT];
  for (int y = 0; y < HEIGHT; y++)
    y_bin_map[y] = y_to_bin(y);

  // Initialize FFTW3 & Hann Window
  double* in = fftw_alloc_real (FFT_SIZE);
  ACE_ASSERT (in);
  fftw_complex* out = fftw_alloc_complex (NUM_BINS);
  ACE_ASSERT (out);
  fftw_plan plan =
    fftw_plan_dft_r2c_1d (FFT_SIZE, in, out, 0 /*FFTW_ESTIMATE*/);

  double window_fn[FFT_SIZE];
  for (int i = 0; i < FFT_SIZE; i++)
    window_fn[i] = 0.5 * (1.0 - std::cos (2.0 * M_PI * i / (FFT_SIZE - 1)));

  ACE_INT16 pcm_buffer_a[FFT_SIZE];
  double magnitudes_db_a[NUM_BINS];

  bool running = true;
#if defined (SDL_USE)
#else
  int result;
#endif // SDL_USE
  SDL_Event event;
  while (running)
  {
    size_t bytes_captured = 0;
    while (running && bytes_captured < sizeof (ACE_INT16[FFT_SIZE]))
    {
      while (SDL_PollEvent (&event))
      {
        switch (event.type)
        {
          case SDL_QUIT:
          {
            running = false;
            break;
          }
          case SDL_KEYDOWN:
          {
            if (event.key.keysym.sym == SDLK_ESCAPE)
              running = false;
            break;
          }
          default:
            break;
        } // end SWITCH
      } // end WHILE
      if (!running)
        break;

      size_t samples_read = 0;
      if (!readStdIn_in)
        goto continue_2;

      samples_read =
        ACE_OS::fread (pcm_buffer_a, sizeof (ACE_INT16), FFT_SIZE, stdin);
      if (samples_read < FFT_SIZE)
      {
        // If stdin ends or pauses, fill remaining with silence
        ACE_OS::memset (pcm_buffer_a + samples_read, 0, (FFT_SIZE - samples_read) * sizeof (ACE_INT16));
      } // end IF
      bytes_captured = sizeof (ACE_INT16[FFT_SIZE]);

      continue;

continue_2:
#if defined (SDL_USE)
#else
      Uint32 queued_bytes = SDL_GetQueuedAudioSize (capture_device);
      if (queued_bytes == 0)
      {
        SDL_Delay (1);
        continue;
      } // end IF

      size_t bytes_remaining = sizeof (ACE_INT16[FFT_SIZE]) - bytes_captured;
      Uint32 bytes_to_read =
        std::min (queued_bytes, static_cast<Uint32> (bytes_remaining));
      Uint32 bytes_read =
        SDL_DequeueAudio (capture_device,
                          reinterpret_cast<Uint8*> (pcm_buffer_a) + bytes_captured,
                          bytes_to_read);
      bytes_captured += bytes_read;
#endif // SDL_USE
    } // end WHILE
    if (!running)
      break;

    // [Apply Hann window and] normalize ACE_INT16 [-32768, 32767] -> [-1.0, 1.0]
    for (int i = 0; i < FFT_SIZE; i++)
      if (applyHannWindow_in)
        in[i] = ((double)pcm_buffer_a[i] / 32768.0) * window_fn[i];
      else
        in[i] = ((double)pcm_buffer_a[i] / 32768.0);

    // Execute FFT
    fftw_execute (plan);

    // Compute magnitude in decibels (dB)
    for (int i = 0; i < NUM_BINS; i++)
    {
      double re = out[i][0];
      double im = out[i][1];
      double mag = std::sqrt (re * re + im * im) / (FFT_SIZE / 2.0);
      magnitudes_db_a[i] = 20.0 * std::log10 (mag + 1e-12);
    } // end FOR

    // Shift entire 2D pixel buffer left by 1 pixel
    void* pixels = NULL;
    int pitch = 0;
#if defined (SDL_USE)
#else
    result = SDL_LockTexture (texture, NULL, &pixels, &pitch);
    ACE_ASSERT (!result && pixels && pitch);
#endif // SDL_USE
    ACE_ASSERT (pixels);
    for (int y = 0; y < HEIGHT; y++)
    {
      ACE_UINT32* row = &reinterpret_cast<ACE_UINT32*> (pixels)[y * WIDTH];
      ACE_OS::memmove (row, row + 1, (WIDTH - 1) * sizeof (ACE_UINT32));

      // Draw newest frequency slice on the far-right column (WIDTH - 1)
      int bin = y_bin_map[y];
      double norm_db = (magnitudes_db_a[bin] - MIN_DB) / (MAX_DB - MIN_DB);
      row[WIDTH - 1] = intensity_to_argb (norm_db);
    } // end FOR
#if defined (SDL_USE)
#else
    SDL_UnlockTexture (texture);
#endif // SDL_USE

#if defined (SDL_USE)
#else
    // Render updated texture to screen
    //result = SDL_UpdateTexture (texture, NULL, pixels, WIDTH * sizeof (ACE_UINT32));
    //ACE_ASSERT (!result);
    result = SDL_RenderClear (renderer);
    ACE_ASSERT (!result);
    result = SDL_RenderCopy (renderer, texture, NULL, NULL);
    ACE_ASSERT (!result);
    SDL_RenderPresent (renderer);
#endif // SDL_USE
  } // end WHILE

  // Cleanup
#if defined (SDL_USE)
#else
  if (!readStdIn_in)
  {
    SDL_PauseAudioDevice (capture_device, 1);
    SDL_CloseAudioDevice (capture_device);
  } // end IF
#endif // SDL_USE
  fftw_destroy_plan (plan);
  fftw_free (in);
  fftw_free (out);
#if defined (SDL_USE)
  // free (pixels);
#else
  SDL_DestroyTexture (texture);
  SDL_DestroyRenderer (renderer);
  SDL_DestroyWindow (window);
#endif // SDL_USE
  Common_SDL_Tools::finalizeVideo ();
  SDL_Quit ();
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
  // std::string path_root =
  //   Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
  //                                                     ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY),
  //                                                     false);
  bool read_stdin = false;
  bool log_to_file = false;
  bool trace_information = false;
  bool print_version_and_exit = false;
  bool apply_hann_window = false;
  std::string log_file_name;

  // step1b: parse/process/validate configuration
  if (!do_process_arguments (argc_in,
                             argv_in,
                             read_stdin,
                             log_to_file,
                             trace_information,
                             print_version_and_exit,
                             apply_hann_window))
  {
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
    do_print_version (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    result = EXIT_SUCCESS;

    goto clean;
  } // end IF

  timer.start ();
  // step2: do actual work
  do_work (read_stdin,
           apply_hann_window);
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
