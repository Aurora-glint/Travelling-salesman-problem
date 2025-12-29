#include "mainwindow.h"
#include "ui_mainwindow.h"

// 结构体：绑定城市编号与坐标（编号从1开始）
struct CityInfo {
    int id;         // 城市编号（1,2,3,...）
    QPointF pos;    // 城市坐标（x,y）
};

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

// 随机生成带权无向图（含城市编号、坐标、距离矩阵）
// 参数：cityNum-城市数量，maxX/maxY-坐标最大值（适配绘图区域）
// 返回：pair<城市信息列表（编号+坐标）, 对称距离矩阵>
QPair<QVector<CityInfo>, QVector<QVector<double>>> generateRandomUndirectedGraphWithId(int cityNum, int maxX = 600, int maxY = 400)
{
    QVector<CityInfo> cityList;          // 存储城市编号+坐标
    QVector<QVector<double>> distanceMatrix;  // 距离矩阵（索引=编号-1）

    // 校验城市数量合法性（至少3个，最多50个）
    cityNum = qBound(3, cityNum, 50);
    distanceMatrix.resize(cityNum, QVector<double>(cityNum, 0.0));

    // 1. 随机生成城市（编号从1开始，绑定坐标）
    QRandomGenerator* rg = QRandomGenerator::global();
    for (int i = 0; i < cityNum; ++i) {
        CityInfo city;
        city.id = i + 1;  // 编号：1,2,3,...,cityNum
        // 随机坐标（避开边界50px，避免绘图超出范围）
        city.pos.setX(rg->bounded(50, maxX - 50));
        city.pos.setY(rg->bounded(50, maxY - 50));
        cityList.append(city);
    }

    // 2. 计算对称距离矩阵（矩阵索引=城市编号-1）
    for (int i = 0; i < cityNum; ++i) {
        for (int j = i + 1; j < cityNum; ++j) {
            // 计算城市i+1与城市j+1之间的欧几里得距离
            double dx = cityList[i].pos.x() - cityList[j].pos.x();
            double dy = cityList[i].pos.y() - cityList[j].pos.y();
            double dist = sqrt(dx*dx + dy*dy);
            distanceMatrix[i][j] = dist;
            distanceMatrix[j][i] = dist;  // 无向图对称特性
        }
    }

    return qMakePair(cityList, distanceMatrix);
}

void MainWindow::on_generate_map_clicked(bool checked)
{
    QRandomGenerator* rg =QRandomGenerator::global();
    int pointnum = rg->bounded(5,50);
    if(ui->lineEdit_pointnumber->text()!=""){
        pointnum = ui->lineEdit_pointnumber->text().toInt();
        std::cout<<pointnum<<std::endl;

    }
    else{
        std::cout<<"已使用随机城市数： "+ pointnum<<std::endl;
    }
    //TODO:生成随机点，并绘制
}

