#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{

    delete ui;
}

// 随机生成带权无向图（TSP城市坐标+距离矩阵）
// 参数：cityNum-城市数量，maxX/maxY-坐标最大值（适配绘图区域）
// 返回：pair<城市坐标向量, 对称距离矩阵>
QPair<QVector<QPointF>, QVector<QVector<double>>> generateRandomUndirectedGraph(int cityNum, int maxX = 600, int maxY = 400)
{
    QVector<QPointF> cityPoints;
    QVector<QVector<double>> distanceMatrix(cityNum, QVector<double>(cityNum, 0.0));

    // 校验城市数量合法性（至少3个，避免无效回路）
    if (cityNum < 3) cityNum = 3;
    if (cityNum > 50) cityNum = 50; // 限制最大数量，平衡性能

    // 1. 随机生成城市坐标（避开边界50px，避免绘图超出范围）
    QRandomGenerator* rg = QRandomGenerator::global();
    for (int i = 0; i < cityNum; ++i) {
        int x = rg->bounded(50, maxX - 50);
        int y = rg->bounded(50, maxY - 50);
        cityPoints.append(QPointF(x, y));
    }

    // 2. 计算对称距离矩阵（欧几里得距离，无向图特性：i->j = j->i）
    for (int i = 0; i < cityNum; ++i) {
        for (int j = i + 1; j < cityNum; ++j) {
            double dx = cityPoints[i].x() - cityPoints[j].x();
            double dy = cityPoints[i].y() - cityPoints[j].y();
            double dist = sqrt(dx*dx + dy*dy);
            distanceMatrix[i][j] = dist;
            distanceMatrix[j][i] = dist; // 无向图对称赋值
        }
    }

    return qMakePair(cityPoints, distanceMatrix);
}

void MainWindow::on_generate_map_clicked(bool checked)
{
    QRandomGenerator* rg =QRandomGenerator::global();
    int pointnum = rg->bounded(5,50);
    if(ui->lineEdit_pointnumber->text()!=Null){
        ui->lineEdit_pointnumber->text().toInt();
    }
    //TODO:生成随机点，并绘制
}

