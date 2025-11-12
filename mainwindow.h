#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QAreaSeries>
#include <QtCharts/QValueAxis>
#include <QPushButton>
#include <QVBoxLayout>
#include <QTimer>
#include <QLineEdit>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

using namespace QtCharts;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateGraph();
    void startPlot();
    void stopPlot();
    void setLimit();

private:
    QWidget *centralWidget;
    QVBoxLayout *layout;

    QChart *chart;
    QLineSeries *pressureSeries;
    QLineSeries *limitLine;
    QAreaSeries *areaSeries;
    QChartView *chartView;

    QValueAxis *axisX;
    QValueAxis *axisY;

    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *setLimitButton;
    QLineEdit *limitInput;

    QTimer *timer;

    double time;
    double limitPressure;
    bool limitExceeded;
};

#endif // MAINWINDOW_H
