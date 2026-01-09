#include "citygraphview.h"

CityGraphView::CityGraphView(QWidget *parent)
    : QGraphicsView(parent)
    , m_scene(new QGraphicsScene(this))
    , m_largeCitiesMode(false) {

    setScene(m_scene);
    setSceneRect(0, 0, 855, 855);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

CityGraphView::~CityGraphView() {
    clear();
}

void CityGraphView::setCityGraph(const CityGraph& graph) {
    clear();
    m_graph = graph;
}

void CityGraphView::clear() {
    clearCities();
    clearPath();
    m_scene->clear();
}

void CityGraphView::clearCities() {
    qDeleteAll(m_cityNodes);
    qDeleteAll(m_cityLabels);
    m_cityNodes.clear();
    m_cityLabels.clear();
}

void CityGraphView::clearPath() {
    qDeleteAll(m_pathLines);
    m_pathLines.clear();
}

void CityGraphView::drawCities(bool showLabels) {
    clearCities();

    const auto& cities = m_graph.cities();

    for (const auto& city : cities) {
        // 创建城市节点
        int radius = m_largeCitiesMode ? 2 : 8;
        QColor color = m_largeCitiesMode ? Qt::red : Qt::blue;

        QGraphicsEllipseItem *node = new QGraphicsEllipseItem(
            city.pos.x() - radius, city.pos.y() - radius,
            radius * 2, radius * 2);
        //以城市点为中心，对应模式下半径，绘制圆形
        node->setBrush(color);
        node->setPen(QPen(Qt::black));
        m_scene->addItem(node);//将圆点加入场景
        m_cityNodes.append(node);//将圆点加入数组管理

        // 创建编号标签
        if (showLabels && !m_largeCitiesMode) {
            QGraphicsTextItem *label = new QGraphicsTextItem(QString::number(city.id));
            QFont font("Arial", 9, QFont::Bold);
            label->setFont(font);
            label->setDefaultTextColor(Qt::black);
            label->setPos(city.pos.x() - 4, city.pos.y() - 25);
            m_scene->addItem(label);//将标签加入场景
            m_cityLabels.append(label);//将标签加入数组管理
        }
    }
}

void CityGraphView::drawPath(const QVector<CityInfo>& path, int delayMs) {
    clearPath();

    if (path.size() < 2) return;

    for (int i = 0; i < path.size() - 1; ++i) {
        const CityInfo& from = path[i];
        const CityInfo& to = path[i + 1];
        //线段对象
        QGraphicsLineItem* line = new QGraphicsLineItem(
            from.pos.x(), from.pos.y(),
            to.pos.x(), to.pos.y());

        QPen pen(Qt::red, 3, Qt::SolidLine);
        line->setPen(pen);

        m_scene->addItem(line);//将线段加入场景
        m_pathLines.append(line);//将线段加入数组管理

        // 动画效果
        if (delayMs > 0) {
            QEventLoop loop;//局部事件循环对象
            QTimer::singleShot(delayMs, &loop, &QEventLoop::quit);//一次性定时器
            loop.exec();//启动局部事件循环
        }
    }
}
