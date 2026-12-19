/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_DATE_SCALE_ENGINE_H
#define QWT_DATE_SCALE_ENGINE_H

#include "qwt_global.h"
#include "qwt_date.h"
#include "qwt_scale_engine.h"

#include <memory>

/*!
   \brief A scale engine for date/time values

   QwtDateScaleEngine builds scales from a time intervals.
   Together with QwtDateScaleDraw it can be used for
   axes according to date/time values.

   Years, months, weeks, days, hours and minutes are organized
   in steps with non constant intervals. QwtDateScaleEngine
   classifies intervals and aligns the boundaries and tick positions
   according to this classification.

   Datetime values are expected as the number of milliseconds since
   1970-01-01T00:00:00 Universal Coordinated Time - also known
   as "The Epoch", that can be converted to QDateTime using
   QwtDate::toDateTime().

   \sa QwtDate, QwtPlot::setAxisScaleEngine(),
      QwtAbstractScale::setScaleEngine()
 */
class QWT_EXPORT QwtDateScaleEngine : public QwtLinearScaleEngine
{
    using Inherited = QwtLinearScaleEngine;

  public:
    QwtDateScaleEngine();
    explicit QwtDateScaleEngine( const QTimeZone& );

    ~QwtDateScaleEngine() override;

    void setTimeZone( const QTimeZone& );
    QTimeZone timeZone() const;

    void setWeekAlignment( QwtDate::WeekAlignment );
    QwtDate::WeekAlignment weekAlignment() const;

    void setMaxWeeks( int );
    int maxWeeks() const;

    void autoScale( int maxNumSteps, double& x1, double& x2,
        double& stepSize ) const override;

    QwtScaleDiv divideScale( double x1, double x2,
        int maxMajorSteps, int maxMinorSteps,
        double stepSize = 0.0 ) const override;

    virtual QwtDate::IntervalType intervalType(
        const QDateTime&, const QDateTime&, int maxSteps ) const;

    QDateTime toDateTime( double ) const;

  protected:
    virtual QDateTime alignDate( const QDateTime&, double stepSize,
        QwtDate::IntervalType, bool up ) const;

  private:
    QwtScaleDiv buildScaleDiv( const QDateTime&, const QDateTime&,
        int maxMajorSteps, int maxMinorSteps,
        QwtDate::IntervalType ) const;

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

#endif
