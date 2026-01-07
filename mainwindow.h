#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "citygraph.h"
#include "tspsolver.h"
#include "citygraphview.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_generate_map_clicked();
    void on_load_dataset_button_clicked();
    void on_delete_button_clicked();

    void on_search_button1_clicked();
    void on_search_button2_clicked();
    void on_search_button3_clicked();
    void on_search_button4_clicked();
    void on_search_button5_clicked();
    void on_search_button6_clicked();

private:
    void updateResults(const TSPResult& result);
    void updateCityInfoDisplay();
    void showError(const QString& message);

    Ui::MainWindow *ui;
    CityGraph m_cityGraph;

    // 直接在UI中使用的CityGraphView
    CityGraphView* m_graphView;

    DPSolver m_dpSolver;
    ACOSolver m_acoSolver;
    ChristofidesSolver m_christofidesSolver;
    TabuSearchSolver m_tabuSearchSolver;
    SimulatedAnnealingSolver m_saSolver;
    GeneticAlgorithmSolver m_gaSolver;
};

#endif // MAINWINDOW_H
