#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QHeaderView>
#include <QTableWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>

class BenchmarkWidget;
class SeekGraphWidget;

// Main application window
// Follows systems engineering UI pattern (Wireshark, Qt Creator, pgAdmin)
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void runSingleAlgorithm();
    void runComparison();
    void generateRandomWorkload();
    void clearLogs();

private:
    void setupUI();
    void createMenuBar();
    void createToolBar();
    void createCentralWidget();
    void updateResults(const QString& algorithm, int totalSeek, double avgSeek, int score);
    
    // UI Components
    BenchmarkWidget *benchmarkWidget;
    SeekGraphWidget *seekGraphWidget;
    QTableWidget *resultsTable;
    QTextEdit *logView;
    
    // Input controls
    QSpinBox *headPositionSpin;
    QSpinBox *diskSizeSpin;
    QPushButton *runButton;
    QPushButton *compareButton;
    QPushButton *randomButton;
};

#endif // MAINWINDOW_H
