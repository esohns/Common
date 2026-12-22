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

#include <algorithm>
#include <limits>
#include <typeinfo>

#include "ace/Assert.h"
#include "ace/Basic_Types.h"
#include "ace/Log_Msg.h"
#include "ace/OS.h"

#include "common_macros.h"

template <typename ValueType>
std::enable_if_t<std::is_integral<ValueType>::value, ValueType>
Common_Tools::min (unsigned int numberOfBytes_in,
                   bool isSigned_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::min"));

  switch (numberOfBytes_in)
  {
    case 1:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT8>::min ()
                                                 : std::numeric_limits<ACE_UINT8>::min ());
    case 2:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT16>::min ()
                                                 : std::numeric_limits<ACE_UINT16>::min ());
    case 4:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT32>::min ()
                                                 : std::numeric_limits<ACE_UINT32>::min ());
    case 8:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT64>::min ()
                                                 : std::numeric_limits<ACE_UINT64>::min ());
    default:
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("invalid/unknown value size (was: %u), continuing\n"),
                  numberOfBytes_in));
      break;
    }
  } // end SWITCH

  return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT64>::min ()
                                             : std::numeric_limits<ACE_UINT64>::min ());
}

template <typename ValueType>
std::enable_if_t<std::is_integral<ValueType>::value, ValueType>
Common_Tools::max (unsigned int numberOfBytes_in,
                   bool isSigned_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::max"));

  switch (numberOfBytes_in)
  {
    case 1:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT8>::max ()
                                                 : std::numeric_limits<ACE_UINT8>::max ());
    case 2:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT16>::max ()
                                                 : std::numeric_limits<ACE_UINT16>::max ());
    case 4:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT32>::max ()
                                                 : std::numeric_limits<ACE_UINT32>::max ());
    case 8:
      return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT64>::max ()
                                                 : std::numeric_limits<ACE_UINT64>::max ());
    default:
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("invalid/unknown value size (was: %u), continuing\n"),
                  numberOfBytes_in));
      break;
    }
  } // end SWITCH

  return static_cast<ValueType> (isSigned_in ? std::numeric_limits<ACE_INT64>::max ()
                                             : std::numeric_limits<ACE_UINT64>::max ());
}

template <typename ValueType>
std::enable_if_t<!std::is_integral<ValueType>::value, ValueType>
Common_Tools::min (unsigned int numberOfBytes_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::min"));

  switch (numberOfBytes_in)
  {
    case 4:
    { ACE_ASSERT (ACE_SIZEOF_FLOAT == 4);
      return static_cast<ValueType> (std::numeric_limits<float>::min ());
    }
    case 8:
    { ACE_ASSERT (ACE_SIZEOF_DOUBLE == 8);
      return static_cast<ValueType> (std::numeric_limits<double>::min ());
    }
    case 16:
    { ACE_ASSERT (ACE_SIZEOF_LONG_DOUBLE == 16); // *TODO*: 8 on Win32
      return static_cast<ValueType> (std::numeric_limits<long double>::min ());
    }
    default:
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("invalid/unknown value size (was: %u), continuing\n"),
                  numberOfBytes_in));
      break;
    }
  } // end SWITCH

  return static_cast<ValueType> (-std::numeric_limits<long double>::infinity ());
}

template <typename ValueType>
std::enable_if_t<!std::is_integral<ValueType>::value, ValueType>
Common_Tools::max (unsigned int numberOfBytes_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::max"));

  switch (numberOfBytes_in)
  {
    case 4:
    { ACE_ASSERT (ACE_SIZEOF_FLOAT == 4);
      return static_cast<ValueType> (std::numeric_limits<float>::max ());
    }
    case 8:
    { ACE_ASSERT (ACE_SIZEOF_DOUBLE == 8);
      return static_cast<ValueType> (std::numeric_limits<double>::max ());
    }
    case 16:
    { ACE_ASSERT (ACE_SIZEOF_LONG_DOUBLE == 16); // *TODO*: 8 on Win32
      return static_cast<ValueType> (std::numeric_limits<long double>::max ());
    }
    default:
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("invalid/unknown value size (was: %u), continuing\n"),
                  numberOfBytes_in));
      break;
    }
  } // end SWITCH

  return static_cast<ValueType> (std::numeric_limits<long double>::infinity ());
}

template <typename K,
          typename V>
std::vector<std::pair<K, V> >
Common_Tools::sortMapByValue (const std::map<K, V>& map_in,
                              bool ascending_in)
{
  std::vector<std::pair<K, V>> result_a (map_in.begin (), map_in.end ());

  std::sort (result_a.begin (), result_a.end (),
             [ascending_in] (const std::pair<K, V>& a, const std::pair<K, V>& b) {
               return ascending_in ? a.second < b.second : a.second > b.second;
             });

  return result_a;
}

template <typename ValueType>
ValueType
Common_Tools::byteSwap (ValueType value_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::byteSwap"));

  // *TODO*: preserve signedness ?
  switch (sizeof (ValueType))
  {
    case 1:
    { ACE_ASSERT (false);
      return value_in;
    }
    case 2:
      return static_cast<ValueType> (ACE_SWAP_WORD (*reinterpret_cast<uint16_t*> (&value_in)));
    case 4:
      return static_cast<ValueType> (ACE_SWAP_LONG (*reinterpret_cast<uint32_t*> (&value_in)));
    case 8:
      return static_cast<ValueType> (ACE_SWAP_LONG_LONG (*reinterpret_cast<uint64_t*> (&value_in)));
    default:
    {
      ACE_DEBUG ((LM_ERROR,
                  ACE_TEXT ("invalid/unknown value size (was: %u), aborting\n"),
                  sizeof (ValueType)));
      break;
    }
  } // end SWITCH
  ACE_ASSERT (false);
  return 0;
}

template <typename Type,
          typename Type_2>
bool
Common_Tools::equalType (Type* pointer_in,
                         Type_2* pointer_2_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::equalType"));

  // *NOTE*: "...typeid of a pointer will always be the declared type, because
  //         that's the real type of the pointer itself. To know the real type
  //         of the object the pointer points to, you need to dereference the
  //         pointer to get the actual type..."

  return !ACE_OS::strcmp (typeid (pointer_in).name (),
                          typeid (pointer_2_in).name ());
}

template <typename ValueType>
std::enable_if_t<std::is_integral<ValueType>::value, ValueType>
Common_Tools::getRandomNumber (ValueType begin_in,
                               ValueType end_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::getRandomNumber"));

  // sanity check(s)
  if (unlikely (begin_in == end_in))
    return begin_in;
  if (unlikely (begin_in > end_in))
  {
    ValueType temp = begin_in;
    begin_in = end_in;
    end_in = temp;
  } // end IF

#if defined (ACE_WIN32) || defined (ACE_WIN64)
  if ((end_in - begin_in) < RAND_MAX) // rand() generates [0, RAND_MAX)
#else
  if ((end_in - begin_in) <= RAND_MAX)  // rand() generates [0, RAND_MAX]
#endif // ACE_WIN32 || ACE_WIN64
    return (static_cast<ValueType> (ACE_OS::rand_r (&Common_Tools::randomSeed) % (end_in - begin_in + 1)) + begin_in);

  std::uniform_int_distribution<ValueType> distribution (begin_in, end_in);
  return Common_Tools::getRandomNumber (distribution);
}

template <typename ValueType>
std::enable_if_t<!std::is_integral<ValueType>::value, ValueType>
Common_Tools::getRandomNumber (ValueType begin_in,
                               ValueType end_in)
{
  COMMON_TRACE (ACE_TEXT ("Common_Tools::getRandomNumber"));

  // sanity check(s)
  if (unlikely (begin_in == end_in))
    return begin_in;
  if (unlikely (begin_in > end_in))
  {
    ValueType temp = begin_in;
    begin_in = end_in;
    end_in = temp;
  } // end IF

  std::uniform_real_distribution<ValueType> distribution (begin_in, end_in);
  return Common_Tools::getRandomNumber (distribution);
}
