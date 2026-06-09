// Storage I/O Scheduler - Linux-native storage scheduling simulator and benchmarking utility.
// Copyright (C) 2025-2027 Joyprakash Kalita
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
//

#ifndef SEEKGRAPHWIDGET_H
#define SEEKGRAPHWIDGET_H


#include <QWidget>
#include <QLineSeries>
#include <QChart>
#include <QChartView>
#include <vector>

// Seek pattern visualization widget
// Shows disk head movement over time
class SeekGraphWidget : public QWidget {
    Q_OBJECT

public:
    explicit SeekGraphWidget(QWidget *parent = nullptr);
    void plotSeekPattern(const std::vector<int>& sequence);
    void clear();

private:
    QChart *chart;
    QChartView *chartView;
    QLineSeries *series;
};

#endif // SEEKGRAPHWIDGET_H
