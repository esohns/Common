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

#ifndef COMMON_SDL_TOOLS_H
#define COMMON_SDL_TOOLS_H

#define _SDL_main_h
#define SDL_main_h_
#include "SDL.h"

#include <string>

#include "ace/Global_Macros.h"

#include "common_sdl_common.h"

class Common_SDL_Tools
{
 public:
#if defined (SDL_USE)
  static bool preInitializeVideo (const struct Common_SDL_VideoConfiguration&, // configuration
                                  const std::string&);                         // window/icon caption
  static bool initializeVideo (const struct Common_SDL_VideoConfiguration&, // configuration
                               const std::string&,                          // window/icon caption
                               SDL_Surface*&,                               // return value: window surface
                               bool = true);                                // initialize window surface ?
  static SDL_Surface* initializeScreen (const struct Common_SDL_VideoConfiguration&); // configuration
#elif defined (SDL2_USE) || defined (SDL3_USE)
   static bool preInitializeVideo (const struct Common_SDL_VideoConfiguration&); // configuration
   static bool initializeVideo (const struct Common_SDL_VideoConfiguration&, // configuration
                               const std::string&,                          // window/icon caption
                               SDL_Window*&,                                // return value: window handle
                               SDL_Renderer*&,                              // return value: renderer handle
                               SDL_GLContext&,                              // return value: main GL context handle
                               bool = true);                                // initialize window surface ?
  static bool initializeScreen (const struct Common_SDL_VideoConfiguration&, // configuration
                                const std::string&,                          // window/icon caption
                                SDL_Window*&,                                // return value: main window handle
                                SDL_Renderer*&,                              // return value: renderer handle
                                SDL_GLContext&);                             // return value: main GL context handle
#endif // SDL_USE || SDL2_USE || SDL3_USE
  static void finalizeVideo ();

  // keyboard
#if defined (SDL_USE)
  static std::string keyToString (const SDL_keysym&);
#elif defined (SDL2_USE) || defined (SDL3_USE)
  static std::string keyToString (const SDL_Keysym&);
#endif // SDL_USE || SDL2_USE || SDL3_USE

  // color
  static struct SDL_Color colorToSDLColor (Uint32,                         // RGBA value (SDL format)
                                           const struct SDL_PixelFormat&); // (target) pixel format

  // rectangle
  static SDL_Rect boundingBox (const struct SDL_Rect&,  // rect 1
                               const struct SDL_Rect&); // rect 2
  static SDL_Rect intersect (const struct SDL_Rect&,    // rect 1
                             const struct SDL_Rect&);   // rect 2
  static bool equal (const struct SDL_Rect&,            // rect 1
                     const struct SDL_Rect&);           // rect 2
  // *NOTE*: this returns rect1 - rect2; off course, this works only if the
  // result is a rectangular area, otherwise the result will be {0, 0, 0, 0}
  static SDL_Rect difference (const struct SDL_Rect&, // rect 1
                              const struct SDL_Rect&); // rect 2

 private:
  ACE_UNIMPLEMENTED_FUNC (Common_SDL_Tools ())
  ACE_UNIMPLEMENTED_FUNC (~Common_SDL_Tools ())
  ACE_UNIMPLEMENTED_FUNC (Common_SDL_Tools (const Common_SDL_Tools&))
  ACE_UNIMPLEMENTED_FUNC (Common_SDL_Tools& operator= (const Common_SDL_Tools&))

  // predefined colors
  static bool videoIsPreInitialized;
};

#endif
