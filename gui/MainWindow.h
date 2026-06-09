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
