#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qgraphicsscene.h"
#include <QMainWindow>
#include <QVector>
#include <QPointF>
#include <QRandomGenerator>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <limits>
#include <QMap>
#include <QDebug>
#include <QTimer>
#include <QString>
#include <QElapsedTimer>
#include <cstdlib>
#include <ctime>
#include <map>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QRegularExpression>
#include <QString>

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

    QPair<QVector<CityInfo>, QVector<QVector<double>>> pair;//生成的点和图
    QVector<CityInfo> result_path;//最终路径
    QGraphicsScene* m_scene;
    void drawCities(const QVector<CityInfo>& cityList);//绘制城市点
    void draw_manyCities(const QVector<CityInfo>& cityList);//绘制大量城市
    void clearScene();
    bool largeCities;
    QPair<QVector<CityInfo>, QVector<QVector<double>>> generateRandomUndirectedGraphWithId(
        int cityNum, int maxX, int maxY);
    QVector<QGraphicsEllipseItem*> m_cityNodes;  // 管理城市节点生命周期
    QVector<QGraphicsTextItem*> m_cityLabels;    // 管理编号文本生命周期
    QVector<QGraphicsLineItem*> m_pathLines;  // 管理路径线段生命周期
    void drawPath(const QVector<CityInfo>& path);  // 绘制路径
    void draw_manyPath(const QVector<CityInfo>& path);//大量路径绘制(快速)

    QPair<QVector<CityInfo>, QVector<QVector<double>>> loadCitiesFromDataset(const QString& filePath);
    //从数据集加载城市（返回城市列表 + 距离矩阵）


    QVector<CityInfo> solveTSPByDP(const QVector<CityInfo>& cities,
                                      const QVector<QVector<double>>& distMatrix);
     // 蚁群算法
     QVector<CityInfo> solveTSPByACO(const QVector<CityInfo>& cities,
                                        const QVector<QVector<double>>& distMatrix);

        // Christofides算法（近似算法）
        QVector<CityInfo> solveTSPByChristofides(const QVector<CityInfo>& cities,
                                                 const QVector<QVector<double>>& distMatrix);

        // 禁忌搜索算法
        QVector<CityInfo> solveTSPByTabuSearch(const QVector<CityInfo>& cities,
                                               const QVector<QVector<double>>& distMatrix);

        // 模拟退火算法
        QVector<CityInfo> solveTSPBySimulatedAnnealing(const QVector<CityInfo>& cities,
                                                       const QVector<QVector<double>>& distMatrix);

        // 遗传算法
        QVector<CityInfo> solveTSPByGeneticAlgorithm(const QVector<CityInfo>& cities,
                                                     const QVector<QVector<double>>& distMatrix);

private slots:
    void on_generate_map_clicked(bool checked);

    void on_search_button1_clicked(bool checked);

    void on_search_button2_clicked(bool checked);

    void on_search_button3_clicked(bool checked);

    void on_search_button4_clicked(bool checked);

    void on_search_button5_clicked();

    void on_search_button6_clicked(bool checked);

    //void on_search_button7_clicked(bool checked);

    void on_delete_button_clicked(bool checked);

    void on_load_dataset_button_clicked(bool checked);

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
