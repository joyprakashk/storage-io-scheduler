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
