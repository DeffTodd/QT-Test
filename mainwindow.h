#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QTimer>
#include <QMediaPlayer>

// В Qt 5 модули QtCharts подключаются так:
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>

QT_CHARTS_USE_NAMESPACE  // 👈 обязательно для Qt 5!

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateGraph();
    void startBreathingCycle();
    void checkPressure();

private:
    // Элементы интерфейса
    QWidget *centralWidget;
    QVBoxLayout *layout;
    QChartView *chartView;
    QLineEdit *maxPressureInput;
    QPushButton *startButton;

    // График
    QChart *chart;
    QLineSeries *pressureSeries;

    // Таймеры
    QTimer *breathingTimer;
    QTimer *checkTimer;

    // Звук
    QMediaPlayer *alarmSound;

    // Переменные логики
    int maxPressure;
    int currentPressure;
    bool isInhale;
};

#endif // MAINWINDOW_H
