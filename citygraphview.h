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
    QGraphicsScene* m_scene;
    CityGraph m_graph;
    bool m_largeCitiesMode;

    QVector<QGraphicsEllipseItem*> m_cityNodes;
    QVector<QGraphicsTextItem*> m_cityLabels;
    QVector<QGraphicsLineItem*> m_pathLines;

    void clearCities();
    void clearPath();
};

#endif // CITYGRAPHVIEW_H
