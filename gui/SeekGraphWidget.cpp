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

#include "SeekGraphWidget.h"
#include <QVBoxLayout>

#include <QValueAxis>

SeekGraphWidget::SeekGraphWidget(QWidget *parent)
    : QWidget(parent)
{
    chart = new QChart();
    chart->setTitle("Disk Head Movement Pattern");
    chart->setAnimationOptions(QChart::NoAnimation);
    
    series = new QLineSeries();
    series->setName("Seek Sequence");
    chart->addSeries(series);
    
    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("Request Order");
    axisX->setLabelFormat("%d");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Disk Track");
    axisY->setLabelFormat("%d");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(chartView);
    setLayout(layout);
}

void SeekGraphWidget::plotSeekPattern(const std::vector<int>& sequence) {
    series->clear();
    
    for (size_t i = 0; i < sequence.size(); ++i) {
        series->append(i, sequence[i]);
    }
    
    // Auto-scale axes
    chart->axisX()->setRange(0, sequence.size() - 1);
    
    int minTrack = *std::min_element(sequence.begin(), sequence.end());
    int maxTrack = *std::max_element(sequence.begin(), sequence.end());
    chart->axisY()->setRange(minTrack - 10, maxTrack + 10);
}

void SeekGraphWidget::clear() {
    series->clear();
}
