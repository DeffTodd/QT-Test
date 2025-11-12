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
#include <QMouseEvent>
#include <QPoint>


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

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    
private:
    QWidget *centralWidget;
    QVBoxLayout *layout;

    QPushButton *exitButton;
    QPoint dragPosition;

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

    double lastLabelUpdate = 0.0; // время последнего обновления подписи оси X
    double labelUpdateInterval = 100.0; // обновляем подписи каждые 5 секунд

    double time;
    double limitPressure;
    bool limitExceeded;
};

#endif // MAINWINDOW_H
