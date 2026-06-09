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
#include <QHeaderView>
#include "MainWindow.h"
#include "BenchmarkWidget.h"
#include "SeekGraphWidget.h"
#include "FCFS.h"
#include "SSTF.h"
#include "SCAN.h"
#include "CSCAN.h"
#include "Utils.h"

#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QDockWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QMessageBox>
#include <QFileDialog>
#include <chrono>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Storage I/O Scheduler - Systems Engineering Tool");
    resize(1200, 800);
    
    setupUI();
    createMenuBar();
    createToolBar();
    
    statusBar()->showMessage("Ready - CLI core active");
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    // Central widget with split view
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    
    // Top: Input controls
    QGroupBox *inputGroup = new QGroupBox("Workload Configuration");
    QHBoxLayout *inputLayout = new QHBoxLayout();
    
    inputLayout->addWidget(new QLabel("Head Position:"));
    headPositionSpin = new QSpinBox();
    headPositionSpin->setRange(0, 10000);
    headPositionSpin->setValue(53);
    inputLayout->addWidget(headPositionSpin);
    
    inputLayout->addWidget(new QLabel("Disk Size:"));
    diskSizeSpin = new QSpinBox();
    diskSizeSpin->setRange(1, 10000);
    diskSizeSpin->setValue(200);
    inputLayout->addWidget(diskSizeSpin);
    
    inputLayout->addStretch();
    
    runButton = new QPushButton("Run Single Algorithm");
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runSingleAlgorithm);
    inputLayout->addWidget(runButton);
    
    compareButton = new QPushButton("Compare All Algorithms");
    connect(compareButton, &QPushButton::clicked, this, &MainWindow::runComparison);
    inputLayout->addWidget(compareButton);
    
    randomButton = new QPushButton("Generate Random Workload");
    connect(randomButton, &QPushButton::clicked, this, &MainWindow::generateRandomWorkload);
    inputLayout->addWidget(randomButton);
    
    inputGroup->setLayout(inputLayout);
    mainLayout->addWidget(inputGroup);
    
    // Middle: Results table
    resultsTable = new QTableWidget(0, 5);
    resultsTable->setHorizontalHeaderLabels({"Algorithm", "Total Seek", "Avg Seek", "Score", "Time (us)"});
    resultsTable->setAlternatingRowColors(true);
    resultsTable->horizontalHeader()->setStretchLastSection(true);
    mainLayout->addWidget(resultsTable, 2);
    
    // Bottom: Seek graph
    seekGraphWidget = new SeekGraphWidget();
    mainLayout->addWidget(seekGraphWidget, 3);
    
    setCentralWidget(central);
    
    // Right dock: Log viewer
    QDockWidget *logDock = new QDockWidget("Execution Logs", this);
    logView = new QTextEdit();
    logView->setReadOnly(true);
    logView->setFont(QFont("Courier", 9));
    logDock->setWidget(logView);
    addDockWidget(Qt::RightDockWidgetArea, logDock);
}

void MainWindow::createMenuBar() {
    QMenuBar *menuBar = new QMenuBar(this);
    
    QMenu *fileMenu = menuBar->addMenu("&File");
    fileMenu->addAction("&Export Results...", this, [](){
        // CSV export functionality
    });
    fileMenu->addSeparator();
    fileMenu->addAction("E&xit", this, &QWidget::close);
    
    QMenu *toolsMenu = menuBar->addMenu("&Tools");
    toolsMenu->addAction("&Benchmark Suite...");
    toolsMenu->addAction("&Load Trace File...");
    
    QMenu *helpMenu = menuBar->addMenu("&Help");
    helpMenu->addAction("&Documentation");
    helpMenu->addAction("&About", this, [](){
        QMessageBox::about(nullptr, "About",
            "Storage I/O Scheduler v1.0\n\n"
            "Production-grade disk scheduling simulator\n"
            "Systems engineering tool for storage optimization\n\n"
            "Core: C++17 | GUI: Qt6 | Architecture: 3-Layer");
    });
    
    setMenuBar(menuBar);
}

void MainWindow::createToolBar() {
    QToolBar *toolbar = addToolBar("Main");
    toolbar->addAction("Run", this, &MainWindow::runSingleAlgorithm);
    toolbar->addAction("Compare", this, &MainWindow::runComparison);
    toolbar->addSeparator();
    toolbar->addAction("Clear", this, &MainWindow::clearLogs);
}

void MainWindow::runSingleAlgorithm() {
    logView->append("=== Single Algorithm Execution ===");
    logView->append("Using SSTF for demonstration...");
    
    // Standard test case
    std::vector<int> requests = {98, 183, 37, 122, 14, 124, 65, 67};
    int head = headPositionSpin->value();
    int diskSize = diskSizeSpin->value();
    
    auto start = std::chrono::high_resolution_clock::now();
    SSTF scheduler(requests, head, diskSize);
    scheduler.schedule();
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    int totalSeek = scheduler.getTotalSeekMovement();
    double avgSeek = scheduler.getAverageSeekLength();
    int score = Utils::calculateOptimizationScore(totalSeek, requests.size(), diskSize);
    
    updateResults("SSTF", totalSeek, avgSeek, score);
    seekGraphWidget->plotSeekPattern(scheduler.getSeekSequence());
    
    logView->append(QString("Total Seek: %1, Avg: %2, Score: %3/100")
                    .arg(totalSeek).arg(avgSeek, 0, 'f', 2).arg(score));
    logView->append(QString("Execution time: %1 us").arg(duration.count()));
    
    statusBar()->showMessage(QString("Algorithm completed - %1 seeks").arg(totalSeek));
}

void MainWindow::runComparison() {
    logView->append("=== Algorithm Comparison ===");
    resultsTable->setRowCount(0);
    
    std::vector<int> requests = {98, 183, 37, 122, 14, 124, 65, 67};
    int head = headPositionSpin->value();
    int diskSize = diskSizeSpin->value();
    
    // Run all algorithms
    FCFS fcfs(requests, head, diskSize);
    fcfs.schedule();
    updateResults("FCFS", fcfs.getTotalSeekMovement(), 
                  fcfs.getAverageSeekLength(),
                  Utils::calculateOptimizationScore(fcfs.getTotalSeekMovement(), requests.size(), diskSize));
    
    SSTF sstf(requests, head, diskSize);
    sstf.schedule();
    updateResults("SSTF", sstf.getTotalSeekMovement(), 
                  sstf.getAverageSeekLength(),
                  Utils::calculateOptimizationScore(sstf.getTotalSeekMovement(), requests.size(), diskSize));
    
    SCAN scan(requests, head, diskSize);
    scan.schedule();
    updateResults("SCAN", scan.getTotalSeekMovement(), 
                  scan.getAverageSeekLength(),
                  Utils::calculateOptimizationScore(scan.getTotalSeekMovement(), requests.size(), diskSize));
    
    CSCAN cscan(requests, head, diskSize);
    cscan.schedule();
    updateResults("C-SCAN", cscan.getTotalSeekMovement(), 
                  cscan.getAverageSeekLength(),
                  Utils::calculateOptimizationScore(cscan.getTotalSeekMovement(), requests.size(), diskSize));
    
    logView->append("Comparison complete - all 4 algorithms benchmarked");
    statusBar()->showMessage("Comparison complete");
}

void MainWindow::generateRandomWorkload() {
    logView->append("Generating random workload...");
    auto requests = Utils::generateRandomRequests(10, diskSizeSpin->value());
    
    QString requestStr = "Requests: ";
    for (int r : requests) {
        requestStr += QString::number(r) + " ";
    }
    logView->append(requestStr);
}

void MainWindow::clearLogs() {
    logView->clear();
    resultsTable->setRowCount(0);
    statusBar()->showMessage("Logs cleared");
}

void MainWindow::updateResults(const QString& algorithm, int totalSeek, double avgSeek, int score) {
    int row = resultsTable->rowCount();
    resultsTable->insertRow(row);
    
    resultsTable->setItem(row, 0, new QTableWidgetItem(algorithm));
    resultsTable->setItem(row, 1, new QTableWidgetItem(QString::number(totalSeek)));
    resultsTable->setItem(row, 2, new QTableWidgetItem(QString::number(avgSeek, 'f', 2)));
    resultsTable->setItem(row, 3, new QTableWidgetItem(QString::number(score) + "/100"));
    resultsTable->setItem(row, 4, new QTableWidgetItem("--"));
}
