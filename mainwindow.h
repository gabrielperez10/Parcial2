#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "muParser.h"
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QVector<double> t;
    QVector<double> x;
    QVector<double> y;
    QVector<double> b;

    int N; //size

public slots:
    void plot();
    void integrate();
    void evaluate();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
