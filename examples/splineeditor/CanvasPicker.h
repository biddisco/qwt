/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include <QwtGlobal>
#include <qwt_qt_compat.h>
#include <QObject>

class QPointF;
class QwtPlot;
class QwtPlotCurve;

class CanvasPicker : public QObject
{
  public:
    CanvasPicker( bool sortedX, QwtPlot* plot );
    bool eventFilter( QObject*, QEvent* ) override;

  private:
    void select( const QPointF& );
    void move( const QPointF& );

    QwtPlot* plot();
    const QwtPlot* plot() const;

    QwtPlotCurve* m_selectedCurve;
    qwtsizetype m_selectedPoint;
    const bool m_sortedX;
};
