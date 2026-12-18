#include "stdafx.h"

#include "QApplication"

#include "common_macros.h"

#include "mainwindow.h"

#undef main // *NOTE*: avoid dependency on ACE
int
main (int argc,
      char* argv[])
{
  COMMON_TRACE (ACE_TEXT ("::main"));

  QApplication a (argc, argv);

  MainWindow w;
  w.show ();

  return a.exec ();
}
