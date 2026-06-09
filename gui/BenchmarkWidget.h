#ifndef BENCHMARKWIDGET_H
#define BENCHMARKWIDGET_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>

// Benchmark execution and metrics display
class BenchmarkWidget : public QWidget {
    Q_OBJECT

public:
    explicit BenchmarkWidget(QWidget *parent = nullptr);
    void updateMetrics(int totalSeek, double avgSeek, int score);
    void setRunning(bool running);

private:
    QLabel *totalSeekLabel;
    QLabel *avgSeekLabel;
    QLabel *scoreLabel;
    QProgressBar *progressBar;
};

#endif // BENCHMARKWIDGET_H
