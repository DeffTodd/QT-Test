#include "mainwindow.h"
#include <QPainter>
#include <QtMath>
#include <QValueAxis>
#include <QBrush>
#include <QPen>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      time(0.0),
      limitPressure(50.0),
      limitExceeded(false)
{
    setWindowTitle("Синусоидальное давление с ограничением");
    resize(800, 600);

    // --- Центральный виджет и layout ---
    centralWidget = new QWidget(this);
    layout = new QVBoxLayout(centralWidget);
    setCentralWidget(centralWidget);

    // --- График ---
    chart = new QChart();
    pressureSeries = new QLineSeries();
    pressureSeries->setName("Давление");

    // Линия лимита
    limitLine = new QLineSeries();
    limitLine->setName("Порог");
    limitLine->setColor(Qt::red);

    // Область (для заливки при превышении)
    areaSeries = new QAreaSeries(pressureSeries);
    areaSeries->setColor(Qt::transparent);
    areaSeries->setPen(QPen(Qt::blue, 2));

    chart->addSeries(areaSeries);
    chart->addSeries(limitLine);

    axisX = new QValueAxis();
    axisY = new QValueAxis();
    axisX->setRange(0, 100);
    axisY->setRange(0, 50);
    axisX->setTitleText("Время");
    axisY->setTitleText("Давление (мм рт. ст.)");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    areaSeries->attachAxis(axisX);
    areaSeries->attachAxis(axisY);
    limitLine->attachAxis(axisX);
    limitLine->attachAxis(axisY);

    chart->setTitle("График давления (синус)");
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    layout->addWidget(chartView);

    // --- Элементы управления ---
    QHBoxLayout *inputLayout = new QHBoxLayout();
    limitInput = new QLineEdit();
    limitInput->setPlaceholderText("Введите верхний предел (мм рт. ст.)");
    setLimitButton = new QPushButton("Ввод");
    inputLayout->addWidget(limitInput);
    inputLayout->addWidget(setLimitButton);
    layout->addLayout(inputLayout);

    startButton = new QPushButton("Запуск");
    stopButton = new QPushButton("Стоп");
    stopButton->setEnabled(false);

    QHBoxLayout *butn_layout = new QHBoxLayout();
    butn_layout->addWidget(startButton);
    butn_layout->addWidget(stopButton);
    layout->addLayout(butn_layout);

    // --- Таймер ---
    timer = new QTimer(this);
    timer->setInterval(50);

    connect(timer, &QTimer::timeout, this, &MainWindow::updateGraph);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startPlot);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::stopPlot);
    connect(setLimitButton, &QPushButton::clicked, this, &MainWindow::setLimit);

    // Отрисовать пороговую линию
    limitLine->append(0, limitPressure);
    limitLine->append(100, limitPressure);
}

MainWindow::~MainWindow() {}

void MainWindow::setLimit()
{
    bool ok = false;
    double val = limitInput->text().toDouble(&ok);
    if (ok && val > 0) {
        limitPressure = val;
        limitLine->clear();
        limitLine->append(axisX->min(), limitPressure);
        limitLine->append(axisX->max(), limitPressure);

        if (limitPressure > axisY->max()) {
            axisY->setRange(0, limitPressure + 10);
        }
    }
}

void MainWindow::startPlot()
{
    if (limitExceeded) {
        // сброс заливки, если был превышен порог
        areaSeries->setColor(Qt::transparent);
        limitExceeded = false;
    }

    startButton->setEnabled(false);
    stopButton->setEnabled(true);

    timer->start();
}

void MainWindow::stopPlot()
{
    timer->stop();
    startButton->setEnabled(true);
    stopButton->setEnabled(false);
}

void MainWindow::updateGraph()
{
    double value = 25.0 + 25.0 * qSin(time * 0.1);
    pressureSeries->append(time, value);

    // Двигаем окно графика
    if (time > 100)
        axisX->setRange(time - 100, time);

    // Обновляем линию лимита
    limitLine->replace(0, QPointF(axisX->min(), limitPressure));
    limitLine->replace(1, QPointF(axisX->max(), limitPressure));

    // Проверяем превышение
    if (value >= limitPressure && !limitExceeded) {
        limitExceeded = true;
        timer->stop();
        areaSeries->setColor(QColor(255, 0, 0, 100)); // полупрозрачный красный
        startButton->setEnabled(true);
        stopButton->setEnabled(false);
    }

    time += 1.0;
}
