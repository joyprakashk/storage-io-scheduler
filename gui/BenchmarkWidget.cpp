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

#include "BenchmarkWidget.h"
#include <QVBoxLayout>

#include <QGroupBox>

BenchmarkWidget::BenchmarkWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    
    QGroupBox *metricsGroup = new QGroupBox("Performance Metrics");
    QVBoxLayout *metricsLayout = new QVBoxLayout();
    
    totalSeekLabel = new QLabel("Total Seek Movement: --");
    avgSeekLabel = new QLabel("Average Seek Length: --");
    scoreLabel = new QLabel("Optimization Score: --/100");
    
    metricsLayout->addWidget(totalSeekLabel);
    metricsLayout->addWidget(avgSeekLabel);
    metricsLayout->addWidget(scoreLabel);
    
    progressBar = new QProgressBar();
    progressBar->setRange(0, 0);
    progressBar->setVisible(false);
    metricsLayout->addWidget(progressBar);
    
    metricsGroup->setLayout(metricsLayout);
    layout->addWidget(metricsGroup);
    setLayout(layout);
}

void BenchmarkWidget::updateMetrics(int totalSeek, double avgSeek, int score) {
    totalSeekLabel->setText(QString("Total Seek Movement: %1").arg(totalSeek));
    avgSeekLabel->setText(QString("Average Seek Length: %1").arg(avgSeek, 0, 'f', 2));
    scoreLabel->setText(QString("Optimization Score: %1/100").arg(score));
}

void BenchmarkWidget::setRunning(bool running) {
    progressBar->setVisible(running);
}
