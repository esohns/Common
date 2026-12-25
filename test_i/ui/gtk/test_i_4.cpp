#include "stdafx.h"

#if defined (WEBKIT_SUPPORT)
#include "webkit2/webkit2.h"
#endif // WEBKIT_SUPPORT
#if defined (CEF_SUPPORT)
#if defined (ACE_WIN32) || defined (ACE_WIN64)
#include "gdk/gdkwin32.h"
#endif // ACE_WIN32 || ACE_WIN64

#include "include/cef_app.h"
#include "include/cef_client.h"
#include "include/cef_browser.h"
#endif // CEF_SUPPORT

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
#include "common_tools.h"

#include "common_log_tools.h"

#include "common_timer_tools.h"

#include "common_ui_gtk_builder_definition.h"
#include "common_ui_gtk_manager_common.h"

#include "common_test_i_defines.h"

#include "test_i_gtk_callbacks.h"
#include "test_i_gtk_defines.h"

#define DEFAULT_URL "http://acid3.acidtests.org/"

//////////////////////////////////////////

GtkEntry* entry = NULL;
#if defined (WEBKIT_SUPPORT)
WebKitWebView* web_view = NULL;
#endif // WEBKIT_SUPPORT
#if defined (CEF_SUPPORT)
class SimpleApp;
CefRefPtr<SimpleApp> g_app = nullptr;
class SimpleClient;
CefRefPtr<SimpleClient> g_client = nullptr;
CefRefPtr<CefBrowser> g_browser = nullptr;

class SimpleApp
 : public CefApp
 , public CefBrowserProcessHandler
{
 public:
  CefRefPtr<CefBrowserProcessHandler> GetBrowserProcessHandler () override { return this; }

  void OnBeforeCommandLineProcessing (const CefString& process_type,
                                      CefRefPtr<CefCommandLine> command_line) override
  {
      // Optional: forces software rendering and avoids AMD DXVA/GPU driver probes
      command_line->AppendSwitch("disable-gpu");
      command_line->AppendSwitch("disable-gpu-compositing");
  }

  IMPLEMENT_REFCOUNTING (SimpleApp);
};

class SimpleClient
 : public CefClient
 , public CefLifeSpanHandler
{
 public:
  CefRefPtr<CefLifeSpanHandler> GetLifeSpanHandler() override { return this; }

  void OnAfterCreated (CefRefPtr<CefBrowser> browser) override
  {
    g_browser = browser;
  }

  void OnBeforeClose (CefRefPtr<CefBrowser> browser) override
  {
    g_browser = nullptr;
  }

  IMPLEMENT_REFCOUNTING (SimpleClient);
};

void
on_drawing_area_realize_cb (GtkWidget* widget,
                            gpointer data)
{
  GdkWindow* gdk_window = gtk_widget_get_window (widget);
    
  // Ensure the widget has its own native Win32 HWND rather than sharing its parent's
  gdk_window_ensure_native (gdk_window);
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  HWND parent_hwnd = static_cast<HWND> (gdk_win32_window_get_handle (gdk_window));
#endif // ACE_WIN32 || ACE_WIN64

  GtkAllocation allocation;
  gtk_widget_get_allocation (widget, &allocation);

  CefRect rect (0, 0, allocation.width, allocation.height);
  CefWindowInfo window_info;
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  window_info.SetAsChild (parent_hwnd, rect);
#endif // ACE_WIN32 || ACE_WIN64

  CefBrowserSettings browser_settings;
  CefBrowserHost::CreateBrowser (window_info,
                                 g_client,
                                 ACE_TEXT_ALWAYS_CHAR (DEFAULT_URL),
                                 browser_settings,
                                 nullptr,
                                 nullptr);
}

void
on_drawing_area_unrealize_cb (GtkWidget* widget,
                              gpointer data)
{
  // g_source_remove (g_timer_id);
  if (g_browser)
  {
    g_browser->GetHost ()->CloseBrowser (true); g_browser = nullptr;
  } // end IF
}

void
on_drawing_area_size_allocate_cb (GtkWidget* widget,
                                  GdkRectangle* allocation,
                                  gpointer data)
{
  if (!g_browser)
    return;
#if defined (ACE_WIN32) || defined (ACE_WIN64)
  HWND cef_hwnd = g_browser->GetHost ()->GetWindowHandle ();
  if (cef_hwnd)
  {
    SetWindowPos (cef_hwnd, nullptr, 
                  0, 0, allocation->width, allocation->height, 
                  SWP_NOZORDER | SWP_NOACTIVATE);
  } // end IF
#endif // ACE_WIN32 || ACE_WIN64
}
#endif // CEF_SUPPORT

void
on_button_clicked_cb (GtkWidget* widget,
                      GdkEventButton* event,
                      gpointer data)
{
  ACE_UNUSED_ARG (widget);
  ACE_UNUSED_ARG (event);
  ACE_UNUSED_ARG (data);

  // sanity check(s)
  ACE_ASSERT (entry);
#if defined (WEBKIT_SUPPORT)
  ACE_ASSERT (web_view);

  webkit_web_view_load_uri (web_view, gtk_entry_get_text (entry));
#endif // WEBKIT_SUPPORT
#if defined (CEF_SUPPORT)
  ACE_ASSERT (g_browser);

  g_browser->GetMainFrame ()->LoadURL (gtk_entry_get_text (entry));
#endif // CEF_SUPPORT
}

gboolean
idle_load_webview_cb (gpointer data)
{
  // sanity check(s)
  struct Common_UI_GTK_CBData* ui_cb_data_p =
    static_cast<struct Common_UI_GTK_CBData*> (data);
  ACE_ASSERT (ui_cb_data_p);
  Common_UI_GTK_BuildersIterator_t iterator =
    ui_cb_data_p->UIState->builders.find (ACE_TEXT_ALWAYS_CHAR (COMMON_UI_DEFINITION_DESCRIPTOR_MAIN));
  ACE_ASSERT (iterator != ui_cb_data_p->UIState->builders.end ());

  GtkDialog* dialog_p =
    GTK_DIALOG (gtk_builder_get_object ((*iterator).second.second,
                                        ACE_TEXT_ALWAYS_CHAR (TEST_I_UI_GTK_DIALOG_MAIN_NAME)));
  ACE_ASSERT (dialog_p);
  // GtkWidget* action_area =
  //   // gtk_dialog_get_action_area (dialog_p);
  //   GTK_WIDGET (gtk_builder_get_object ((*iterator).second.second,
  //                                       ACE_TEXT_ALWAYS_CHAR ("dialog_actionarea")));
  // ACE_ASSERT (action_area);

  GtkBox* box_p =
    GTK_BOX (gtk_builder_get_object ((*iterator).second.second,
                                     ACE_TEXT_ALWAYS_CHAR (TEST_I_UI_GTK_DIALOG_BOX_NAME)));
  ACE_ASSERT (box_p);
  GList* children = gtk_container_get_children (GTK_CONTAINER (box_p));
  std::vector<std::string> child_ids_a =
    { ACE_TEXT_ALWAYS_CHAR ("box_main_2"),
      ACE_TEXT_ALWAYS_CHAR ("vbox3") };
  for (GList* iter = children;
       iter != NULL;
       iter = g_list_next (iter))
  {
    GtkWidget* child = GTK_WIDGET (iter->data);
    const gchar* id = gtk_buildable_get_name (GTK_BUILDABLE (child));
    std::vector<std::string>::iterator iterator_2 =
      id ? std::find (child_ids_a.begin (), child_ids_a.end (), id)
         : child_ids_a.end ();
    if (iterator_2 != child_ids_a.end ())
    {
      // ACE_DEBUG ((LM_DEBUG,
      //             ACE_TEXT ("removing child: %s\n"),
      //             ACE_TEXT (id)));
      gtk_widget_destroy (child);
    } // end IF
    // else
    //   ACE_DEBUG ((LM_DEBUG,
    //               ACE_TEXT ("keeping child: %s\n"),
    //               ACE_TEXT (id ? id : ACE_TEXT_ALWAYS_CHAR ("<null>"))));
  } // end FOR
  g_list_free (children);

  GtkBox* hbox = NULL;
  GtkButton* button = NULL;
  hbox = GTK_BOX (gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0));
  entry = GTK_ENTRY (gtk_entry_new ());
  gtk_entry_set_text (entry, ACE_TEXT_ALWAYS_CHAR (DEFAULT_URL));
  gtk_box_pack_start (hbox, GTK_WIDGET (entry), TRUE, TRUE, 0);
  button =
    GTK_BUTTON (gtk_button_new_with_label (ACE_TEXT_ALWAYS_CHAR ("Go")));
  g_signal_connect (G_OBJECT (button),
                    ACE_TEXT_ALWAYS_CHAR ("clicked"),
                    G_CALLBACK (on_button_clicked_cb),
                    NULL);
  gtk_box_pack_start (hbox, GTK_WIDGET (button), FALSE, TRUE, 0);
  gtk_box_pack_start (box_p, GTK_WIDGET (hbox), FALSE, TRUE, 0);

#if defined (WEBKIT_SUPPORT)
  web_view = WEBKIT_WEB_VIEW (webkit_web_view_new ());
  webkit_web_view_load_uri (web_view, ACE_TEXT_ALWAYS_CHAR (DEFAULT_URL));
  gtk_box_pack_start (box_p, GTK_WIDGET (web_view), TRUE, TRUE, 0);
#endif // WEBKIT_SUPPORT
#if defined (CEF_SUPPORT)
  GtkWidget* drawing_area = gtk_drawing_area_new ();
  g_signal_connect (G_OBJECT (drawing_area),
                    ACE_TEXT_ALWAYS_CHAR ("realize"),
                    G_CALLBACK (on_drawing_area_realize_cb),
                    NULL);
  g_signal_connect (G_OBJECT (drawing_area),
                    ACE_TEXT_ALWAYS_CHAR ("unrealize"),
                    G_CALLBACK (on_drawing_area_unrealize_cb),
                    NULL);
  g_signal_connect (G_OBJECT (drawing_area),
                    ACE_TEXT_ALWAYS_CHAR ("size-allocate"),
                    G_CALLBACK (on_drawing_area_size_allocate_cb),
                    NULL);
  gtk_box_pack_start (box_p, drawing_area, TRUE, TRUE, 0);

  // Tick CEF work every ~10ms (100 FPS cap)
  //g_timer_id = g_timeout_add (10,
  //                            cef_message_loop_tick_cb,
  //                            NULL);
#endif // CEF_SUPPORT

  gtk_window_resize (GTK_WINDOW (dialog_p), 900, 600);

  gtk_widget_show_all (GTK_WIDGET (dialog_p));

  return G_SOURCE_REMOVE;
}

//////////////////////////////////////////

void
do_print_usage (const std::string& programName_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_print_usage"));

  // enable verbatim boolean output
  std::cout.setf (std::ios::boolalpha);

  std::string module_name =
    ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY);
  module_name += ACE_DIRECTORY_SEPARATOR_STR;
  module_name += ACE_TEXT_ALWAYS_CHAR (COMMON_TEST_I_UI_SUBDIRECTORY);
  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      module_name,
                                                      true);

  std::cout << ACE_TEXT_ALWAYS_CHAR ("usage: ")
            << programName_in
            << ACE_TEXT_ALWAYS_CHAR (" [OPTIONS]")
            << std::endl
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("currently available options:")
            << std::endl;
  std::string ui_definition_file_path = path_root;
  ui_definition_file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  ui_definition_file_path += ACE_TEXT_ALWAYS_CHAR (TEST_U_UI_DEFINITION_FILE);
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-g [FILEPATH]: ui definition file [")
            << ui_definition_file_path
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-l           : log to file [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
  std::cout << ACE_TEXT_ALWAYS_CHAR ("-t           : trace information [")
            << false
            << ACE_TEXT_ALWAYS_CHAR ("]")
            << std::endl;
}

bool
do_process_arguments (int argc_in,
                      ACE_TCHAR** argv_in, // cannot be const...
                      std::string& UIDefinitionFilePath_out,
                      bool& logToFile_out,
                      bool& traceInformation_out)
{
  COMMON_TRACE (ACE_TEXT ("::do_process_arguments"));

  std::string module_name =
    ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY);
  module_name += ACE_DIRECTORY_SEPARATOR_STR;
  module_name += ACE_TEXT_ALWAYS_CHAR (COMMON_TEST_I_UI_SUBDIRECTORY);
  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      module_name,
                                                      true);

  // initialize results
  UIDefinitionFilePath_out = path_root;
  UIDefinitionFilePath_out += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  UIDefinitionFilePath_out += ACE_TEXT_ALWAYS_CHAR (TEST_U_UI_DEFINITION_FILE);
  logToFile_out = false;
  traceInformation_out = false;

  ACE_Get_Opt argument_parser (argc_in,
                               argv_in,
                               ACE_TEXT ("g:lt"),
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
      case 'g':
      {
        UIDefinitionFilePath_out =
          ACE_TEXT_ALWAYS_CHAR (argument_parser.opt_arg ());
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
         const std::string& UIDefinitionFilePath_in)
{
  COMMON_TRACE (ACE_TEXT ("::do_work"));

  Common_UI_GTK_Configuration_t gtk_configuration;
  struct Common_UI_GTK_CBData ui_cb_data;
  Common_UI_GtkBuilderDefinition_t gtk_ui_definition;
  Common_UI_GTK_Manager_t* gtk_manager_p =
    COMMON_UI_GTK_MANAGER_SINGLETON::instance ();
  ACE_ASSERT (gtk_manager_p);
  Common_UI_GTK_State_t& state_r =
    const_cast<Common_UI_GTK_State_t&> (gtk_manager_p->getR ());

  gtk_configuration.argc = argc_in;
  gtk_configuration.argv = argv_in;
  gtk_configuration.CBData = &ui_cb_data;
  gtk_configuration.eventHooks.finiHook = idle_finalize_UI_cb;
  gtk_configuration.eventHooks.initHook = idle_initialize_UI_cb;
  gtk_configuration.definition = &gtk_ui_definition;

  ui_cb_data.UIState = &state_r;
  ui_cb_data.progressData.state = &state_r;

  state_r.builders[ACE_TEXT_ALWAYS_CHAR (COMMON_UI_DEFINITION_DESCRIPTOR_MAIN)] =
    std::make_pair (UIDefinitionFilePath_in, static_cast<GtkBuilder*> (NULL));
  state_r.userData = &ui_cb_data;

  int result = gtk_manager_p->initialize (gtk_configuration);
  if (!result)
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to Common_UI_GTK_Manager_T::initialize(), returning\n")));
    return;
  } // end IF

  gtk_manager_p->start (NULL);
  ACE_Time_Value timeout (0,
                          COMMON_UI_GTK_TIMEOUT_DEFAULT_MANAGER_INITIALIZATION_MS * 20 * 1000);
  result = ACE_OS::sleep (timeout);
  if (result == -1)
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to ACE_OS::sleep(%#T): \"%m\", continuing\n"),
                &timeout));
  if (!gtk_manager_p->isRunning ())
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to start GTK event dispatch, returning\n")));
    return;
  } // end IF

  g_idle_add (idle_load_webview_cb,
              &ui_cb_data);

  gtk_manager_p->wait (false);
}

int
ACE_TMAIN (int argc_in,
           ACE_TCHAR* argv_in[])
{
  COMMON_TRACE (ACE_TEXT ("::main"));

  int result = EXIT_FAILURE, result_2 = -1;

  // step0: initialize
#if defined (CEF_SUPPORT)
  CefMainArgs main_args_c (GetModuleHandle (nullptr));
  g_app = new SimpleApp ();
  int exit_code = CefExecuteProcess (main_args_c, g_app, nullptr);
  if (exit_code >= 0)
    return exit_code;

  CefSettings settings;
  settings.multi_threaded_message_loop = true;
  settings.no_sandbox = true; // Simplifies Windows setup during development
  CefString (&settings.root_cache_path).FromASCII (std::string (std::string ("C:\\temp\\cef_cache\\") + std::to_string (GetCurrentProcessId ())).c_str ());
  CefInitialize (main_args_c, settings, g_app, nullptr);
  g_client = new SimpleClient ();
#endif // CEF_SUPPORT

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
  Common_Tools::initialize (true,   // COM ?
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
  std::string module_name =
    ACE_TEXT_ALWAYS_CHAR (COMMON_LOCATION_TEST_I_SUBDIRECTORY);
  module_name += ACE_DIRECTORY_SEPARATOR_STR;
  module_name += ACE_TEXT_ALWAYS_CHAR (COMMON_TEST_I_UI_SUBDIRECTORY);
  std::string path_root =
    Common_File_Tools::getConfigurationDataDirectory (ACE_TEXT_ALWAYS_CHAR (Common_PACKAGE_NAME),
                                                      module_name,
                                                      true);

  std::string ui_definition_file_path = path_root;
  ui_definition_file_path += ACE_DIRECTORY_SEPARATOR_CHAR_A;
  ui_definition_file_path += ACE_TEXT_ALWAYS_CHAR (TEST_U_UI_DEFINITION_FILE);
  bool log_to_file = false;
  bool trace_information = false;
  std::string log_file_name;

  // step1b: parse/process/validate configuration
  if (!do_process_arguments (argc_in,
                             argv_in,
                             ui_definition_file_path,
                             log_to_file,
                             trace_information))
  {
    do_print_usage (ACE_TEXT_ALWAYS_CHAR (ACE::basename (argv_in[0], ACE_DIRECTORY_SEPARATOR_CHAR)));

    goto clean;
  } // end IF
  if (!Common_File_Tools::isReadable (ui_definition_file_path))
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
                                     log_file_name,     // log file name
                                     false,             // log to syslog ?
                                     false,             // trace messages ?
                                     trace_information, // debug messages ?
                                     NULL))             // logger ?
  {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("failed to Common_Log_Tools::initialize(), aborting\n")));

    goto clean;
  } // end IF

  timer.start ();
  // step2: do actual work
  do_work (argc_in,
           argv_in,
           ui_definition_file_path);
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

#if defined (CEF_SUPPORT)
  if (g_client)
  {
    g_client = nullptr;
  } // end IF
  if (g_app)
  {
    g_app = nullptr;
  } // end IF
  CefShutdown ();
#endif // CEF_SUPPORT

  return result;
}
