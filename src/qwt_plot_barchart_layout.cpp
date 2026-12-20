/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_barchart_layout.h"
#include "qwt_scale_map.h"
#include "qwt_math_utils.h"
#include "qwt_plot_item.h"

#include <qrect.h>

static inline double qwtTransformWidth(
    const QwtScaleMap& map, double value, double width )
{
    const double w2 = 0.5 * width;

    const double v1 = map.transform( value - w2 );
    const double v2 = map.transform( value + w2 );

    return qAbs( v2 - v1 );
}

class QwtPlotBarChartLayout::PrivateData
{
  public:
    LayoutPolicy layoutPolicy = AutoAdjustSamples;
    double layoutHint = 0.5;
    int spacing = 10;
    int margin = 5;
    double baseline = 0.0;
};

QwtPlotBarChartLayout::QwtPlotBarChartLayout( QwtPlotItem* item )
    : m_item( *item )
    , m_data( new PrivateData )
{
    m_item.setItemAttribute( QwtPlotItem::Legend, true );
    m_item.setItemAttribute( QwtPlotItem::AutoScale, true );
    m_item.setItemAttribute( QwtPlotItem::Margins, true );
    m_item.setZ( 19.0 );
}

//! Destructor
QwtPlotBarChartLayout::~QwtPlotBarChartLayout()
{
}

/*!
   The combination of layoutPolicy() and layoutHint() define how the width
   of the bars is calculated

   \param policy Layout policy

   \sa layoutPolicy(), layoutHint()
 */
void QwtPlotBarChartLayout::setLayoutPolicy( LayoutPolicy policy )
{
    if ( policy != m_data->layoutPolicy )
    {
        m_data->layoutPolicy = policy;
        m_item.itemChanged( QwtPlotItem::UpdatePlot );
    }
}

/*!
   The combination of layoutPolicy() and layoutHint() define how the width
   of the bars is calculated

   \return Layout policy of the chart item
   \sa setLayoutPolicy(), layoutHint()
 */
QwtPlotBarChartLayout::LayoutPolicy
QwtPlotBarChartLayout::layoutPolicy() const
{
    return m_data->layoutPolicy;
}

/*!
   The combination of layoutPolicy() and layoutHint() define how the width
   of the bars is calculated

   \param hint Layout hint

   \sa LayoutPolicy, layoutPolicy(), layoutHint()
 */
void QwtPlotBarChartLayout::setLayoutHint( double hint )
{
    hint = qwtMaxF( 0.0, hint );
    if ( hint != m_data->layoutHint )
    {
        m_data->layoutHint = hint;
        m_item.itemChanged( QwtPlotItem::UpdatePlot );
    }
}

/*!
   The combination of layoutPolicy() and layoutHint() define how the width
   of the bars is calculated

   \return Layout policy of the chart item
   \sa LayoutPolicy, setLayoutHint(), layoutPolicy()
 */
double QwtPlotBarChartLayout::layoutHint() const
{
    return m_data->layoutHint;
}

/*!
   \brief Set the spacing

   The spacing is the distance between 2 samples ( bars for QwtPlotBarChart or
   a group of bars for QwtPlotMultiBarChart ) in paint device coordinates.

   \sa spacing()
 */
void QwtPlotBarChartLayout::setSpacing( int spacing )
{
    spacing = qMax( spacing, 0 );
    if ( spacing != m_data->spacing )
    {
        m_data->spacing = spacing;
        m_item.itemChanged( QwtPlotItem::UpdatePlot );
    }
}

/*!
   \return Spacing between 2 samples ( bars or groups of bars )
   \sa setSpacing(), margin()
 */
int QwtPlotBarChartLayout::spacing() const
{
    return m_data->spacing;
}
/*!
   \brief Set the margin

   The margin is the distance between the outmost bars and the contentsRect()
   of the canvas. The default setting is 5 pixels.

   \param margin Margin

   \sa spacing(), margin()
 */
void QwtPlotBarChartLayout::setMargin( int margin )
{
    margin = qMax( margin, 0 );
    if ( margin != m_data->margin )
    {
        m_data->margin = margin;
        m_item.itemChanged( QwtPlotItem::UpdatePlot );
    }
}

/*!
   \return Margin between the outmost bars and the contentsRect()
   of the canvas.

   \sa setMargin(), spacing()
 */
int QwtPlotBarChartLayout::margin() const
{
    return m_data->margin;
}

/*!
   \brief Set the baseline

   The baseline is the origin for the chart. Each bar is
   painted from the baseline in the direction of the sample
   value. In case of a horizontal orientation() the baseline
   is interpreted as x - otherwise as y - value.

   The default value for the baseline is 0.

   \param value Value for the baseline

   \sa baseline(), QwtPlotBarChart::orientation(),
       QwtPlotMultiBarChart::orientation()
 */
void QwtPlotBarChartLayout::setBaseline( double value )
{
    if ( value != m_data->baseline )
    {
        m_data->baseline = value;
        m_item.itemChanged( QwtPlotItem::UpdatePlot );
    }
}

/*!
   \return Value for the origin of the bar chart
   \sa setBaseline(), QwtPlotBarChart::orientation(),
       QwtPlotMultiBarChart::orientation()
 */
double QwtPlotBarChartLayout::baseline() const
{
    return m_data->baseline;
}

/*!
   Calculate the width for a sample in paint device coordinates

   \param map Scale map for the corresponding scale
   \param canvasSize Size of the canvas in paint device coordinates
   \param boundingSize Bounding size of the chart in plot coordinates
                       ( used in AutoAdjustSamples mode )
   \param value Value of the sample
   \param numSamples Number of samples in the chart

   \return Sample width
   \sa layoutPolicy(), layoutHint()
 */
double QwtPlotBarChartLayout::sampleWidth( const QwtScaleMap& map,
    double canvasSize, double boundingSize, double value,
    qwtsizetype numSamples ) const
{
    double width;

    switch( m_data->layoutPolicy )
    {
        case ScaleSamplesToAxes:
        {
            width = qwtTransformWidth( map, value, m_data->layoutHint );
            break;
        }
        case ScaleSampleToCanvas:
        {
            width = canvasSize * m_data->layoutHint;
            break;
        }
        case FixedSampleSize:
        {
            width = m_data->layoutHint;
            break;
        }
        case AutoAdjustSamples:
        default:
        {
            double w = 1.0;
            if ( numSamples > 1 )
            {
                w = qAbs( boundingSize / ( numSamples - 1 ) );
            }

            width = qwtTransformWidth( map, value, w );
            width -= m_data->spacing;
            width = qwtMaxF( width, m_data->layoutHint );
        }
    }

    return width;
}

/*!
   \brief Calculate a hint for the canvas margin

   Bar charts need to reserve some space for displaying the bars
   for the first and the last sample.  The hint is calculated
   from the layoutHint() depending on the layoutPolicy().

   The margins are in target device coordinates ( pixels on screen )

   \param xMap Maps x-values into pixel coordinates.
   \param yMap Maps y-values into pixel coordinates.
   \param canvasRect Contents rectangle of the canvas in painter coordinates
   \param orientation Chart orientation
   \param numSamples Number of samples in the chart
   \param dataRect Bounding rectangle of the series
   \param left Returns the left margin
   \param top Returns the top margin
   \param right Returns the right margin
   \param bottom Returns the bottom margin

   \sa layoutPolicy(), layoutHint(), QwtPlotItem::Margins
       QwtPlot::getCanvasMarginsHint(), QwtPlot::updateCanvasMargins()
 */
void QwtPlotBarChartLayout::getCanvasMarginHint( const QwtScaleMap& xMap,
    const QwtScaleMap& yMap, const QRectF& canvasRect,
    Qt::Orientation orientation, qwtsizetype numSamples,
    const QRectF& dataRect,
    double& left, double& top, double& right, double& bottom ) const
{
    double hint = -1.0;

    switch( layoutPolicy() )
    {
        case ScaleSampleToCanvas:
        {
            if ( orientation == Qt::Vertical )
                hint = 0.5 * canvasRect.width() * m_data->layoutHint;
            else
                hint = 0.5 * canvasRect.height() * m_data->layoutHint;

            break;
        }
        case FixedSampleSize:
        {
            hint = 0.5 * m_data->layoutHint;
            break;
        }
        case AutoAdjustSamples:
        case ScaleSamplesToAxes:
        default:
        {
            if ( numSamples <= 0 )
                break;

            // doesn't work for nonlinear scales

            double spacing = 0.0;
            double sampleWidthS = 1.0;

            if ( layoutPolicy() == ScaleSamplesToAxes )
            {
                sampleWidthS = qwtMaxF( m_data->layoutHint, 0.0 );
            }
            else
            {
                spacing = m_data->spacing;

                if ( numSamples > 1 )
                {
                    sampleWidthS = qAbs( dataRect.width() / ( numSamples - 1 ) );
                }
            }

            double ds, w;
            if ( orientation == Qt::Vertical )
            {
                ds = qAbs( xMap.sDist() );
                w = canvasRect.width();
            }
            else
            {
                ds = qAbs( yMap.sDist() );
                w = canvasRect.height();
            }

            const double sampleWidthP = ( w - spacing * ( numSamples - 1 ) )
                * sampleWidthS / ( ds + sampleWidthS );

            hint = 0.5 * sampleWidthP;
            hint += qMax( m_data->margin, 0 );
        }
    }

    if ( orientation == Qt::Vertical )
    {
        left = right = hint;
        top = bottom = -1.0; // no hint
    }
    else
    {
        left = right = -1.0; // no hint
        top = bottom = hint;
    }
}
