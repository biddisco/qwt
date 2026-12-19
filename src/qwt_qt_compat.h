/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_QT_COMPAT_H
#define QWT_QT_COMPAT_H

#include "qwt_global.h"

#include <type_traits>

/*!
   \file
   \brief Compatibility definitions for Qt 5 and Qt 6

   Qt 6 uses \c qsizetype for container sizes and indices, while Qt 5
   uses signed \c int values. The type aliases and cast helper defined
   in this file allow writing implementation code that works with both
   Qt versions.
 */

/*!
   \brief Type for container sizes and indices

   \c qwtsizetype is the type used for sizes and indices throughout
   the Qwt API. On Qt 6 it is an alias for \c qsizetype. Since
   \c qsizetype is not available on Qt 5, \c qwtsizetype is defined as
   \c std::ptrdiff_t there, allowing for the larger range of 64-bit
   integers on 64-bit platforms.

   \note Qwt does not perform comprehensive range checks when accessing
   Qt 5 containers with \c qwtsizetype. Application code must avoid using
   Qt 5 containers with data sets that exceed their supported range.

   \sa qwtindextype, qwtQtIndexCast()
 */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    using qwtsizetype = qsizetype;
#else
    #include <cstddef>

    using qwtsizetype = std::ptrdiff_t;
#endif

/*!
   \brief Type for container indices in Qt 5/6-independent code

   On Qt 6 \c qwtindextype is an alias for \c qsizetype, on Qt 5 for
   \c int. It is used for accessing Qt containers without compiler
   warnings about implicit sign conversions in Qwt implementation code.

   \note This type is not intended to be used in the public API.

   \sa qwtsizetype, qwtQtIndexCast()
 */
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    using qwtindextype = qsizetype;
#else
    using qwtindextype = int;
#endif

/*!
   \brief Returns an index that already has type \c qwtindextype

   This overload is enabled when \c T is \c qwtindextype and returns
   \a index without casting it.

   \tparam T Type of \a index
   \param index Index to return
   \return \a index unchanged

   \sa qwtindextype
 */
template< typename T >
constexpr typename std::enable_if<
    std::is_same< T, qwtindextype >::value, qwtindextype >::type
qwtQtIndexCast( T index )
{
    return index;
}

/*!
   \brief Converts an index to \c qwtindextype

   This overload is enabled when \c T is not \c qwtindextype and casts
   \a index to \c qwtindextype.

   \tparam T Type of \a index
   \param index Index to convert
   \return \a index as \c qwtindextype

   \sa qwtindextype, qwtsizetype
 */
template< typename T >
constexpr typename std::enable_if<
    !std::is_same< T, qwtindextype >::value, qwtindextype >::type
qwtQtIndexCast( T index )
{
    return static_cast< qwtindextype >( index );
}

/*!
   \brief Returns a const reference to \a value

   This helper has the same semantics as \c std::as_const and \c qAsConst.
   It does not copy the value. The rvalue overload is deleted to prevent
   returning a reference to a temporary.

   \tparam T Type of \a value
   \param value Value to reference
   \return A const reference to \a value
 */
template< typename T >
constexpr typename std::add_const< T >::type& qwtAsConst( T& value ) noexcept
{
    return value;
}

template< typename T >
void qwtAsConst( const T&& ) = delete;

#endif
