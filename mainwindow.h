#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qgraphicsscene.h"
#include <QMainWindow>
#include <QVector>
#include <QPointF>
#include <QRandomGenerator>
#include <cmath>
#include <iostream>

// 结构体：绑定城市编号与坐标（编号从1开始）
struct CityInfo {
    int id;         // 城市编号（1,2,3,...）
    QPointF pos;    // 城市坐标（x,y）
};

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
    QGraphicsScene* m_scene;
    void drawLine();
    void drawCities(const QVector<CityInfo>& cityList);
    void clearScene();
    QPair<QVector<CityInfo>, QVector<QVector<double>>> pair;
    QVector<CityInfo> result_path;

private slots:
    void on_generate_map_clicked(bool checked);


private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
