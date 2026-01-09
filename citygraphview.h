#ifndef CITYGRAPHVIEW_H
#define CITYGRAPHVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QTimer>
#include <QEventLoop>
#include "citygraph.h"

class CityGraphView : public QGraphicsView {
    Q_OBJECT

public:
    explicit CityGraphView(QWidget *parent = nullptr);
    ~CityGraphView();

    void setCityGraph(const CityGraph& graph);
    void clear();

    void drawCities(bool showLabels = true);
    void drawPath(const QVector<CityInfo>& path, int delayMs = 0);

    void setLargeCitiesMode(bool enable) { m_largeCitiesMode = enable; }
    bool largeCitiesMode() const { return m_largeCitiesMode; }

private:
    QGraphicsScene* m_scene;// 绘图场景
    CityGraph m_graph;// 绑定的城市图数据
    bool m_largeCitiesMode;// 显示模式标识

    QVector<QGraphicsEllipseItem*> m_cityNodes;// 存储所有城市节点图形项
    QVector<QGraphicsTextItem*> m_cityLabels;// 存储所有城市标签图形项
    QVector<QGraphicsLineItem*> m_pathLines;// 存储所有路径线段图形项

    void clearCities();
    void clearPath();
};

#endif // CITYGRAPHVIEW_H
