#include "mainwindow.h"
#include <QPainter>
#include <QtMath>
#include <QValueAxis>
#include <QBrush>
#include <QPen>
#include <QGraphicsDropShadowEffect>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      time(0.0),
      limitPressure(50.0),
      limitExceeded(false)
{
    setWindowTitle("Синусоидальное давление с ограничением");
    resize(900, 600);

    // --- Убираем стандартную рамку и фон ---
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setAttribute(Qt::WA_TranslucentBackground);

    // --- Центральный виджет и layout ---
    centralWidget = new QWidget(this);
    layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(15, 15, 15, 15);
    layout->setSpacing(10);
    setCentralWidget(centralWidget);

    
    centralWidget->setStyleSheet(R"(
    QWidget {
        background-color: #cde1ffff;
        border: none;
        border-radius: 15px;
        
    }
)");

    // --- Кнопка выхода ---
    exitButton = new QPushButton("✕", this);
    exitButton->setFixedSize(50, 50);
    exitButton->move(width() - 65, 15);
    exitButton->raise();
    exitButton->setStyleSheet(R"(
        QPushButton {
            background-color: transparent;
            color: white;
            border: none;
            border-radius: 15px;
            font-weight: bold;
            font-size: 20px;
        }
        QPushButton:hover {
            background-color: #1565c0;
        }
        QPushButton:pressed {
            background-color: #a10d0dff;
        }
    )");
    connect(exitButton, &QPushButton::clicked, this, &QMainWindow::close);


    // --- График ---
chart = new QChart();
chart->setTitle("График дыхания");
chart->setTitleFont(QFont("Segoe UI Semibold", 24));

chart->setAnimationOptions(QChart::AllAnimations);
chart->setMargins(QMargins(10, 10, 10, 10));

// Фон графика — градиент
QLinearGradient backgroundGradient;
backgroundGradient.setStart(QPointF(0, 0));
backgroundGradient.setFinalStop(QPointF(0, 1));
backgroundGradient.setColorAt(0.0, QColor("#1100ffff")); // голубой сверху
backgroundGradient.setColorAt(1.0, QColor("#00ffddff")); // белый снизу
chart->setBackgroundBrush(backgroundGradient);
chart->setBackgroundRoundness(12);

// Убираем рамку вокруг диаграммы
chart->setBackgroundPen(Qt::NoPen);

// --- Серия давления ---
pressureSeries = new QLineSeries();
pressureSeries->setName("Давление");
pressureSeries->setPen(QPen(QColor("#1565c0"), 3)); // синий
pressureSeries->setPointsVisible(false);

// --- Область под графиком ---
areaSeries = new QAreaSeries(pressureSeries);
areaSeries->setName("Давление");
areaSeries->setColor(QColor(21, 101, 192, 50)); // мягкий прозрачный синий
areaSeries->setPen(QPen(QColor("#1565c0"), 2));

// --- Линия предела ---
limitLine = new QLineSeries();
limitLine->setName("Порог");
limitLine->setColor(QColor("#d32f2f"));
limitLine->setPen(QPen(QColor("#d32f2f"), 2, Qt::DashLine));

// --- Добавляем серии ---
chart->addSeries(areaSeries);
chart->addSeries(limitLine);

axisX = new QValueAxis();
axisY = new QValueAxis();

axisX->setRange(0, 100);
axisX->setTickCount(6);
axisX->setTitleText("Время (с)");
axisX->setLabelsFont(QFont("Segoe UI", 10));
axisX->setTitleFont(QFont("Segoe UI Semibold", 11));
axisX->setLinePen(QPen(QColor("#90caf9"), 1.2));
axisX->setGridLinePen(QPen(QColor(0, 0, 0, 20)));
axisX->setMinorGridLineVisible(false);

axisY->setRange(0, 60); // фиксированная ось Y
axisY->setTickCount(7);
axisY->setTitleText("Давление (мм рт. ст.)");
axisY->setLabelsFont(QFont("Segoe UI", 10));
axisY->setTitleFont(QFont("Segoe UI Semibold", 11));
axisY->setLinePen(QPen(QColor("#90caf9"), 1.2));
axisY->setGridLinePen(QPen(QColor(0, 0, 0, 20)));
axisY->setMinorGridLineVisible(false);

chart->addAxis(axisX, Qt::AlignBottom);
chart->addAxis(axisY, Qt::AlignLeft);

areaSeries->attachAxis(axisX);
areaSeries->attachAxis(axisY);

limitLine->attachAxis(axisX);
limitLine->attachAxis(axisY);

// --- Отрисовка пороговой линии ---
limitLine->append(axisX->min(), limitPressure);
limitLine->append(axisX->max(), limitPressure);

// --- Тень под графиком ---
QGraphicsDropShadowEffect *chartShadow = new QGraphicsDropShadowEffect(chart);
chartShadow->setBlurRadius(20);
chartShadow->setOffset(2, 3);
chartShadow->setColor(QColor(0, 0, 0, 60));

// --- Виджет для графика ---
chartView = new QChartView(chart);
//chartView->setRenderHint(QPainter::Antialiasing);
chartView->setGraphicsEffect(chartShadow);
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

    // --- Стилизация всех элементов ---
    QString style = R"(
        QLineEdit {
            border: 2px solid #90caf9;
            border-radius: 8px;
            padding: 6px 8px;
            font-size: 14px;
        }
        QLineEdit:focus {
            border-color: #1976d2;
        }
        QPushButton {
            background-color: #2196f3;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 8px 16px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #1976d2;
        }
        QPushButton:pressed {
            background-color: #0d47a1;
        }
    )";
    setStyleSheet(style);

    stopButton->setStyleSheet(style);
    startButton->setStyleSheet(style);
    setLimitButton->setStyleSheet(style);

    // --- Таймер ---
    timer = new QTimer(this);
    timer->setInterval(20);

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
    
    if (time > 100)
        axisX->setRange(time - 100, time);

    limitLine->replace(0, QPointF(axisX->min(), limitPressure));
    limitLine->replace(1, QPointF(axisX->max(), limitPressure));

    if (value >= limitPressure && !limitExceeded) {
        limitExceeded = true;
        timer->stop();
        areaSeries->setColor(QColor(255, 0, 0, 100));
        startButton->setEnabled(true);
        stopButton->setEnabled(false);
    }



    time += 1;
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        dragPosition = event->globalPos() - frameGeometry().topLeft();
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton)
        move(event->globalPos() - dragPosition);
}