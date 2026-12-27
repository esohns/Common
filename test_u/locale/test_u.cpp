#include "stdafx.h"

#include <iostream>
#include <locale>
#include <string>

#include "ace/Log_Msg.h"

#include "common_defines.h"
#include "common_macros.h"
#include "common_os_tools.h"

#undef main // *NOTE*: avoid dependency on ACE
int
main (int argc,
      char *argv[])
{
  COMMON_TRACE (ACE_TEXT ("::main"));

  // *NOTE*: the default locale is the 'C' locale (as in:
  //         'std::setlocale(LC_ALL, "C")')
  //         --> replace with (C++-)US-ASCII
  std::locale locale;
  try {
    std::locale us_ascii_locale (ACE_TEXT_ALWAYS_CHAR ("C"));
    locale = us_ascii_locale;
  } catch (std::runtime_error& exception_in) {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("caught exception in std::locale(\"%s\"): \"%s\", aborting\n"),
                ACE_TEXT (COMMON_LOCALE_EN_US_ASCII_STRING),
                ACE_TEXT (exception_in.what ())));
    Common_OS_Tools::printLocales ();
    return EXIT_FAILURE;
  } catch (...) {
    ACE_DEBUG ((LM_ERROR,
                ACE_TEXT ("caught exception in std::locale(\"%s\"), aborting\n"),
                ACE_TEXT (COMMON_LOCALE_EN_US_ASCII_STRING)));
    Common_OS_Tools::printLocales ();
    return EXIT_FAILURE;
  }

  ////////////////////////////////////////

  // enable verbatim boolean output
  std::cout.setf (std::ios::boolalpha);

  std::string test_string (ACE_TEXT_ALWAYS_CHAR ("Ù"));
  for (std::string::const_iterator iterator = test_string.begin ();
       iterator != test_string.end ();
       ++iterator)
  {
    std::cout << "'" << *iterator << "'"
              << " isalpha: " << std::isalpha (*iterator, locale)
              << std::endl;
  } // end FOR

  return EXIT_SUCCESS;
}
