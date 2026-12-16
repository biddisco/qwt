/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_MATH_UTILS_H
#define QWT_MATH_UTILS_H

#include "qwt_qt_compat.h"
#include <cmath>

/*
    On systems, where qreal is a float you often run into
    compiler issues with qMin/qMax because of accidentally
    comparing doubles with floats.

    Nowadays it is very unlikely to have a platform where
    Qt has been configured with "-qreal float". Nontheless
    we still use the macros below for the implementation of Qwt.
 */

//! \return Minimum of a and b.
constexpr inline float qwtMinF( float a, float b )
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr inline double qwtMinF( double a, double b )
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr inline qreal qwtMinF( float a, double b )
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr inline qreal qwtMinF( double a, float b )
{
    return ( a < b ) ? a : b;
}

//! \return Maximum of a and b.
constexpr inline float qwtMaxF( float a, float b )
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr inline double qwtMaxF( double a, double b )
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr inline qreal qwtMaxF( float a, double b )
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr inline qreal qwtMaxF( double a, float b )
{
    return ( a < b ) ? b : a;
}

/*!
    \brief Returns a non-negative index.

    If \a index is negative, 0 is returned.
    Otherwise, \a index is returned unchanged.
*/
constexpr inline qwtsizetype qwtNormalizedIndex( qwtsizetype index )
{
    return ( index >= 0 ) ? index : 0;
}

/*
    Since Qt 6.10 some additional checks/assertions have been
    added to qFloor/qCeil when being built in debug mode.
    As values might be from application code we don't want
    these assertions.
 */

// #define QWT_MATH_VALUE_CHECKS

#ifdef QWT_MATH_VALUE_CHECKS
#include <qmath.h>
#endif

/*!
    The same as qCeil without additional checks that happen
    when Qt has been built in debug mode. 

    \return Ceiling of value.
 */
inline int qwtCeil( qreal value )
{
#ifdef QWT_MATH_VALUE_CHECKS
    return qCeil( value );
#else
    using std::ceil;
    return int( ceil( value ) );
#endif
}
/*!
    The same as qFloor without additional checks that happen
    when Qt has been built in debug mode

    \return Floor of value.
 */
inline int qwtFloor( qreal value )
{
#ifdef QWT_MATH_VALUE_CHECKS
    return qFloor( value );
#else
    using std::floor;
    return int( floor( value ) );
#endif
}

#undef QWT_MATH_VALUE_CHECKS

#endif
