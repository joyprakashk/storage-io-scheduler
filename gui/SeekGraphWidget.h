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
