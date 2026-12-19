/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_BARCHART_LAYOUT_H
#define QWT_PLOT_BARCHART_LAYOUT_H

#include "qwt_global.h"
#include "qwt_qt_compat.h"

#include <qnamespace.h>
#include <memory>

class QwtPlotItem;
class QwtPlotBarChart;
class QwtPlotMultiBarChart;
class QwtScaleMap;
class QRectF;

/*!
   \brief layout properties and calculations shared by
          QwtPlotBarChart and QwtPlotMultiBarChart

   In opposite to almost all other plot items bar charts can't be
   displayed inside of their bounding rectangle and need a special
   API  how to calculate the width of the bars and how they affect
   the layout of the attached plot.

   This class is intended only as a base class of QwtPlotBarChart and
   QwtPlotMultiBarChart. Its private constructor enforces this restriction.

   \sa QwtPlotBarChart, QwtPlotMultiBarChart
 */
class QWT_EXPORT QwtPlotBarChartLayout
{
    friend class QwtPlotBarChart;
    friend class QwtPlotMultiBarChart;

  public:
    /*!
        \brief Mode how to calculate the bar width

        setLayoutPolicy(), setLayoutHint(), barWidthHint()
     */
    enum LayoutPolicy
    {
        /*!
           The sample width is calculated by dividing the bounding rectangle
           by the number of samples. The layoutHint() is used as a minimum width
           in paint device coordinates.

           \sa boundingRectangle()
         */
        AutoAdjustSamples,

        /*!
           layoutHint() defines an interval in axis coordinates
         */
        ScaleSamplesToAxes,

        /*!
           The bar width is calculated by multiplying layoutHint()
           with the height or width of the canvas.

           \sa boundingRectangle()
         */
        ScaleSampleToCanvas,

        /*!
           layoutHint() defines a fixed width in paint device coordinates.
         */
        FixedSampleSize
    };

    void setLayoutPolicy( LayoutPolicy );
    LayoutPolicy layoutPolicy() const;

    void setLayoutHint( double );
    double layoutHint() const;

    void setSpacing( int );
    int spacing() const;

    void setMargin( int );
    int margin() const;

    void setBaseline( double );
    double baseline() const;

  protected:
    virtual ~QwtPlotBarChartLayout();

    double sampleWidth( const QwtScaleMap& map,
        double canvasSize, double boundingSize,
        double value, qwtsizetype numSamples ) const;

    void getCanvasMarginHint(
        const QwtScaleMap& xMap, const QwtScaleMap& yMap,
        const QRectF& canvasRect, Qt::Orientation orientation,
        qwtsizetype numSamples, const QRectF& dataRect,
        double& left, double& top, double& right, double& bottom ) const;

  private:
    explicit QwtPlotBarChartLayout( QwtPlotItem* );

    QwtPlotItem& m_item;
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

#endif
