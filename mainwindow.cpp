#include "mainwindow.h"
#include "qgraphicsitem.h"
#include "ui_mainwindow.h"
#include "qgraphicsscene.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    // 初始化绘图场景（绑定 UI 中的 QGraphicsView 控件）
    m_scene = new QGraphicsScene(this);
    // 设置场景范围（与 QGraphicsView 大小一致，避免超出显示）
    m_scene->setSceneRect(0, 0, 600, 400);  // 适配 600x400 大小的视图
    ui->graphicsView->setScene(m_scene);    // 绑定场景到视图
    // 禁用滚动条（避免城市点靠近边缘时出现滚动条）
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);



    delete ui;
}

// 随机生成带权无向图（含城市编号、坐标、距离矩阵）
// 参数：cityNum-城市数量，maxX/maxY-坐标最大值（适配绘图区域）
// 返回：pair<城市信息列表（编号+坐标）, 对称距离矩阵>
// 兼容高版本Qt的带编号随机无向图生成函数
QPair<QVector<CityInfo>, QVector<QVector<double>>> generateRandomUndirectedGraphWithId(int cityNum, int maxX = 600, int maxY = 400)
{
    QVector<CityInfo> cityList;
    QVector<QVector<double>> distanceMatrix;  // 先声明，不直接初始化

    // 1. 校验城市数量（3~50个，避免无效数据）
    cityNum = qBound(3, cityNum, 50);

    // 2. 随机生成城市（编号+坐标）
    QRandomGenerator* rg = QRandomGenerator::global();
    for (int i = 0; i < cityNum; ++i) {
        CityInfo city;
        city.id = i + 1;  // 编号从1开始
        city.pos.setX(rg->bounded(50, maxX - 50));  // 避开边界
        city.pos.setY(rg->bounded(50, maxY - 50));
        cityList.append(city);
    }

    // 3. 初始化距离矩阵（兼容高版本Qt：分两步，先扩行，再逐行扩列）
    distanceMatrix.resize(cityNum);  // 第一步：扩展矩阵为 cityNum 行
    for (int i = 0; i < cityNum; ++i) {
        // 第二步：每行扩展为 cityNum 列，并用 0.0 初始化
        distanceMatrix[i].resize(cityNum);
    }

    // 4. 计算对称距离矩阵（欧几里得距离，无向图特性）
    for (int i = 0; i < cityNum; ++i) {
        for (int j = i + 1; j < cityNum; ++j) {
            double dx = cityList[i].pos.x() - cityList[j].pos.x();
            double dy = cityList[i].pos.y() - cityList[j].pos.y();
            double dist = sqrt(dx*dx + dy*dy);
            distanceMatrix[i][j] = dist;
            distanceMatrix[j][i] = dist;  // 无向图对称赋值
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
        std::cout<<"已使用随机城市数："<< pointnum<<std::endl;
    }
    //TODO:生成随机点，并绘制
    pair = generateRandomUndirectedGraphWithId(pointnum);
    drawCities(pair.first);
}


// 核心函数：绘制带编号的城市点
void MainWindow::drawCities(const QVector<CityInfo>& cityList)
{
    clearScene();  // 绘制前清空之前的内容（支持重新生成）

    // 遍历所有城市，创建节点和编号
    for (const auto& city : cityList) {
        // 1. 创建城市圆形节点（半径 8px，蓝色填充，黑色边框）
        QGraphicsEllipseItem *node = new QGraphicsEllipseItem(city.pos.x() - 8, city.pos.y() - 8, 16, 1);/* 椭圆左上角 x（圆心偏移半径）*/ /* 椭圆左上角 y（圆心偏移半径）*//* 椭圆宽高（16x16，半径 8）*/
        node->setBrush(Qt::blue);    // 填充色：蓝色
        node->setPen(QPen(Qt::black));     // 边框色：黑色
        m_scene->addItem(node);      // 添加到场景
        m_cityNodes.append(node);    // 存入容器（便于后续清空）

        // 2. 创建城市编号文本（节点上方，黑色粗体）
        QGraphicsTextItem *label = new QGraphicsTextItem(QString::number(city.id));
        QFont font("Arial", 10, QFont::Bold);  // 字体：Arial，10号，粗体
        label->setFont(font);
        label->setDefaultTextColor(Qt::black);  // 文本色：黑色
        // 文本位置：节点上方居中（避免遮挡节点）
        label->setPos(
            city.pos.x() - 4,  // 文本 x 偏移（居中）
            city.pos.y() - 25  // 文本 y 偏移（节点上方 17px）
            );
        m_scene->addItem(label);      // 添加到场景
        m_cityLabels.append(label);    // 存入容器（便于后续清空）
    }
}


// 修正：实现 clearScene，释放所有图形项内存（避免泄漏）
void MainWindow::clearScene()
{
    // 1. 释放城市节点和文本的内存（必须先删除对象，再清空容器）
    qDeleteAll(m_cityNodes);
    qDeleteAll(m_cityLabels);
    // 2. 清空容器（避免残留野指针）
    m_cityNodes.clear();
    m_cityLabels.clear();
    // 3. 清空场景（移除所有图形项）
    if (m_scene) {  // 增加空指针判断，避免崩溃
        m_scene->clear();
    }
}
