#include "mainwindow.h"
#include <QPainter>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      maxPressure(100),
      currentPressure(0),
      isInhale(true)
{
    setWindowTitle("Наркозно-дыхательный аппарат");
    resize(800, 600);

    // Центральный виджет и layout
    centralWidget = new QWidget(this);
    layout = new QVBoxLayout(centralWidget);
    setCentralWidget(centralWidget);

    // --- Виджет графика ---
    chart = new QChart();
    pressureSeries = new QLineSeries();
    chart->addSeries(pressureSeries);
    chart->createDefaultAxes();
    chart->setTitle("Давление в лёгких");

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    layout->addWidget(chartView);

    // --- Поле ввода ---
    maxPressureInput = new QLineEdit();
    maxPressureInput->setPlaceholderText("Введите максимальное давление (мм рт. ст.)");
    layout->addWidget(maxPressureInput);

    // --- Кнопка ---
    startButton = new QPushButton("Запустить");
    layout->addWidget(startButton);

    // --- Таймеры ---
    breathingTimer = new QTimer(this);
    breathingTimer->setInterval(100);  // обновление графика

    checkTimer = new QTimer(this);
    checkTimer->setInterval(10000); // проверка давления

    connect(breathingTimer, &QTimer::timeout, this, &MainWindow::updateGraph);
    connect(checkTimer, &QTimer::timeout, this, &MainWindow::checkPressure);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startBreathingCycle);

    // --- Звук ---
    alarmSound = new QMediaPlayer(this);
    alarmSound->setMedia(QUrl("qrc:/alarm.wav"));
}

MainWindow::~MainWindow()
{
}

void MainWindow::updateGraph()
{
    if (isInhale) {
        currentPressure++;
    } else {
        currentPressure--;
    }

    // Цикл дыхания
    if (currentPressure >= maxPressure) {
        isInhale = false;
    } else if (currentPressure <= 0) {
        isInhale = true;
    }

    // Добавляем точку на график
    pressureSeries->append(pressureSeries->count(), currentPressure);

    // Масштаб по Y
    chart->axisY()->setRange(0, maxPressure);
}

void MainWindow::startBreathingCycle()
{
    bool ok = false;
    int val = maxPressureInput->text().toInt(&ok);
    if (ok && val > 0) {
        maxPressure = val;
    } else {
        maxPressure = 100;
    }

    currentPressure = 0;
    pressureSeries->clear();
    isInhale = true;

    breathingTimer->start();
    checkTimer->start();
}

void MainWindow::checkPressure()
{
    if (currentPressure >= maxPressure) {
        alarmSound->play();
    }
}