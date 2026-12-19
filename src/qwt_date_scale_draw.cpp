/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_date_scale_draw.h"
#include "qwt_text.h"

#include <qtimezone.h>

class QwtDateScaleDraw::PrivateData
{
  public:
    explicit PrivateData( const QTimeZone& timeZone )
        : timeZone( timeZone )
    {
        dateFormats[ QwtDate::Millisecond ] = "hh:mm:ss:zzz\nddd dd MMM yyyy";
        dateFormats[ QwtDate::Second ] = "hh:mm:ss\nddd dd MMM yyyy";
        dateFormats[ QwtDate::Minute ] = "hh:mm\nddd dd MMM yyyy";
        dateFormats[ QwtDate::Hour ] = "hh:mm\nddd dd MMM yyyy";
        dateFormats[ QwtDate::Day ] = "ddd dd MMM yyyy";
        dateFormats[ QwtDate::Week ] = "Www yyyy";
        dateFormats[ QwtDate::Month ] = "MMM yyyy";
        dateFormats[ QwtDate::Year ] = "yyyy";
    }

    QTimeZone timeZone;
    QwtDate::WeekAlignment weekAlignment = QwtDate::ISO8601;
    QString dateFormats[ QwtDate::Year + 1 ];
};

QwtDateScaleDraw::QwtDateScaleDraw()
    : QwtDateScaleDraw( QTimeZone::systemTimeZone() )
{
}

/*!
   \brief Constructor

   The default setting is to display tick labels for the
   given time specification. The first week of a year is defined like
   for QwtDate::FirstThursday.

   \param timeSpec Time specification

   \sa setTimeSpec(), setWeek0Type()
 */
QwtDateScaleDraw::QwtDateScaleDraw( const QTimeZone& timeZone )
    : m_data( new PrivateData( timeZone ) )
{
}

//! Destructor
QwtDateScaleDraw::~QwtDateScaleDraw()
{
}

/*!
   Set the time specification used for the tick labels

   \param timeZone Time zone
   \sa timeZone(), toDateTime()
 */
void QwtDateScaleDraw::setTimeZone( const QTimeZone& timeZone )
{
    m_data->timeZone = timeZone;
}

/*!
   \return Time zone used for the tick labels
   \sa setTimeZone(), toDateTime()
 */
QTimeZone QwtDateScaleDraw::timeZone() const
{
    return m_data->timeZone;
}

/*!
   Sets how to align weeks

   \param weekAlignment How to align weeks

   \sa weekAlignment().
   \note The alignment has no effect beside for intervals
         classified as QwtDate::Week.
 */
void QwtDateScaleDraw::setWeekAlignment( QwtDate::WeekAlignment weekAlignment )
{
    m_data->weekAlignment = weekAlignment;
}

/*!
   \return Setting how to align weeks
   \sa setWeekAlignment()
 */
QwtDate::WeekAlignment QwtDateScaleDraw::weekAlignment() const
{
    return m_data->weekAlignment;
}

/*!
   Set the default format string for an datetime interval type

   \param intervalType Interval type
   \param format Default format string

   \sa dateFormat(), dateFormatOfDate(), QwtDate::toString()
 */
void QwtDateScaleDraw::setDateFormat(
    QwtDate::IntervalType intervalType, const QString& format )
{
    if ( intervalType >= QwtDate::Millisecond &&
        intervalType <= QwtDate::Year )
    {
        m_data->dateFormats[ intervalType ] = format;
    }
}

/*!
   \param intervalType Interval type
   \return Default format string for an datetime interval type
   \sa setDateFormat(), dateFormatOfDate()
 */
QString QwtDateScaleDraw::dateFormat(
    QwtDate::IntervalType intervalType ) const
{
    if ( intervalType >= QwtDate::Millisecond &&
        intervalType <= QwtDate::Year )
    {
        return m_data->dateFormats[ intervalType ];
    }

    return QString();
}

/*!
   Format string for the representation of a datetime

   dateFormatOfDate() is intended to be overloaded for
   situations, where formats are individual for specific
   datetime values.

   The default setting ignores dateTime and return
   the default format for the interval type.

   \param dateTime Datetime value
   \param intervalType Interval type
   \return Format string

   \sa setDateFormat(), QwtDate::toString()
 */
QString QwtDateScaleDraw::dateFormatOfDate( const QDateTime& dateTime,
    QwtDate::IntervalType intervalType ) const
{
    Q_UNUSED( dateTime )

    if ( intervalType >= QwtDate::Millisecond &&
        intervalType <= QwtDate::Year )
    {
        return m_data->dateFormats[ intervalType ];
    }

    return m_data->dateFormats[ QwtDate::Second ];
}

/*!
   \brief Convert a value into its representing label

   The value is converted to a datetime value using toDateTime()
   and converted to a plain text using QwtDate::toString().

   \param value Value
   \return Label string.

   \sa dateFormatOfDate()
 */
QwtText QwtDateScaleDraw::label( double value ) const
{
    const QDateTime dt = toDateTime( value );
    const QString fmt = dateFormatOfDate(
        dt, intervalType( scaleDiv() ) );

    return QwtDate::toString( dt, fmt, m_data->weekAlignment );
}

/*!
   Find the less detailed datetime unit, where no rounding
   errors happen.

   \param scaleDiv Scale division
   \return Interval type

   \sa dateFormatOfDate()
 */
QwtDate::IntervalType QwtDateScaleDraw::intervalType(
    const QwtScaleDiv& scaleDiv ) const
{
    int intvType = QwtDate::Year;

    bool alignedToWeeks = true;

    const auto ticks = scaleDiv.ticks( QwtScaleDiv::MajorTick );
    for ( const double tick : ticks )
    {
        const auto dt = toDateTime( tick );
        for ( int j = QwtDate::Second; j <= intvType; j++ )
        {
            const QDateTime dt0 = QwtDate::floor( dt,
                static_cast< QwtDate::IntervalType >( j ),
                m_data->weekAlignment );

            if ( dt0 != dt )
            {
                if ( j == QwtDate::Week )
                {
                    alignedToWeeks = false;
                }
                else
                {
                    intvType = j - 1;
                    break;
                }
            }
        }

        if ( intvType == QwtDate::Millisecond )
            break;
    }

    if ( intvType == QwtDate::Week && !alignedToWeeks )
        intvType = QwtDate::Day;

    return static_cast< QwtDate::IntervalType >( intvType );
}

/*!
   Translate a double value into a QDateTime object.

   \return QDateTime object initialized with timeSpec() and utcOffset().
   \sa timeSpec(), utcOffset(), QwtDate::toDateTime()
 */
QDateTime QwtDateScaleDraw::toDateTime( double value ) const
{
    return QwtDate::toDateTime( value, m_data->timeZone );
}
