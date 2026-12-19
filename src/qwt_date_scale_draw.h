/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_DATE_SCALE_DRAW_H
#define QWT_DATE_SCALE_DRAW_H

#include "qwt_global.h"
#include "qwt_scale_draw.h"
#include "qwt_date.h"

#include <memory>

class QTimeZone;

/*!
   \brief A class for drawing datetime scales

   QwtDateScaleDraw displays values as datetime labels.
   The format of the labels depends on the alignment of
   the major tick labels.

   The default format strings are:

   - Millisecond\n
    "hh:mm:ss:zzz\nddd dd MMM yyyy"
   - Second\n
    "hh:mm:ss\nddd dd MMM yyyy"
   - Minute\n
    "hh:mm\nddd dd MMM yyyy"
   - Hour\n
    "hh:mm\nddd dd MMM yyyy"
   - Day\n
    "ddd dd MMM yyyy"
   - Week\n
    "Www yyyy"
   - Month\n
    "MMM yyyy"
   - Year\n
    "yyyy"

   The format strings can be modified using setDateFormat()
   or individually for each tick label by overloading dateFormatOfDate(),

   Usually QwtDateScaleDraw is used in combination with
   QwtDateScaleEngine, that calculates scales for datetime
   intervals.

   \sa QwtDateScaleEngine, QwtPlot::setAxisScaleDraw()
 */
class QWT_EXPORT QwtDateScaleDraw : public QwtScaleDraw
{
    using Inherited = QwtScaleDraw;

  public:
    explicit QwtDateScaleDraw();
    explicit QwtDateScaleDraw( const QTimeZone& );

    ~QwtDateScaleDraw() override;

    void setDateFormat( QwtDate::IntervalType, const QString& );
    QString dateFormat( QwtDate::IntervalType ) const;

    void setTimeZone( const QTimeZone& );
    QTimeZone timeZone() const;

    void setWeekAlignment( QwtDate::WeekAlignment );
    QwtDate::WeekAlignment weekAlignment() const;

    QwtText label( double ) const override;

    QDateTime toDateTime( double ) const;

  protected:
    virtual QwtDate::IntervalType intervalType(
        const QwtScaleDiv& ) const;

    virtual QString dateFormatOfDate( const QDateTime&,
        QwtDate::IntervalType ) const;

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

#endif
