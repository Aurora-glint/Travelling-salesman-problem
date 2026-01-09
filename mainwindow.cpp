#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QRandomGenerator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_dpSolver(20)
    , m_acoSolver(50, 100)
    , m_tabuSearchSolver(1000, 20)
    , m_saSolver(1000.0, 0.995)
    , m_gaSolver(100, 500) {

    ui->setupUi(this);

    // 直接将ui->graphicsView转换为CityGraphView
    // 注意：在Qt Designer中需要将QGraphicsView提升为CityGraphView
    m_graphView = dynamic_cast<CityGraphView*>(ui->graphicsView);

    // 如果转换失败（没有在Qt Designer中提升），则创建新的
    if (!m_graphView) {
        //qDebug() << "警告：ui->graphicsView不是CityGraphView类型，将重新创建";
        // 保存原graphicsView的位置和大小
        QRect geometry = ui->graphicsView->geometry();
        // 创建新的CityGraphView
        m_graphView = new CityGraphView(ui->centralwidget);
        m_graphView->setGeometry(geometry);
        // 隐藏原graphicsView
        ui->graphicsView->setVisible(false);
        // 将新视图添加到布局（如果存在布局）
        if (ui->centralwidget->layout()) {
            ui->centralwidget->layout()->addWidget(m_graphView);
        }
    }
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_generate_map_clicked() {
    int pointnum = QRandomGenerator::global()->bounded(5, 50);

    if (!ui->lineEdit_pointnumber->text().isEmpty()) {
        bool ok;
        pointnum = ui->lineEdit_pointnumber->text().toInt(&ok);
        if (!ok || pointnum < 3 || pointnum > 500) {
            showError("城市数量应为3-500之间的整数");
            return;
        }
    }

    if (m_cityGraph.generateRandomGraph(pointnum)) {
        m_graphView->setCityGraph(m_cityGraph);
        m_graphView->setLargeCitiesMode(false);
        m_graphView->drawCities(true);
        updateCityInfoDisplay();
    }
}

void MainWindow::on_load_dataset_button_clicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "选择TSP数据集文件",
        ".",
        "TSP文件 (*.tsp *.txt);;所有文件 (*.*)");

    if (filePath.isEmpty()) return;

    if (m_cityGraph.loadFromFile(filePath)) {
        m_graphView->setCityGraph(m_cityGraph);
        m_graphView->setLargeCitiesMode(true);
        m_graphView->drawCities(false);
        updateCityInfoDisplay();
    } else {
        showError("无法加载数据集文件");
    }
}

void MainWindow::on_delete_button_clicked() {
    m_cityGraph.clear();
    m_graphView->clear();

    ui->textBrowser_length->clear();
    ui->textBrowser_time->clear();
    ui->textBrowser_path->clear();
    ui->textBrowser_points->clear();
}

void MainWindow::on_search_button1_clicked() {
    if (m_cityGraph.isEmpty()) {
        showError("请先生成或加载城市数据");
        return;
    }

    TSPResult result = m_dpSolver.solve(m_cityGraph);
    if (result.isValid()) {
        updateResults(result);//更新算法结果
        //绘制路径
        m_graphView->drawPath(result.path, m_graphView->largeCitiesMode() ? 10 : 200);
    } else {
        showError(result.errorMessage);
    }
}

void MainWindow::on_search_button2_clicked() {
    if (m_cityGraph.isEmpty()) {
        showError("请先生成或加载城市数据");
        return;
    }

    TSPResult result = m_acoSolver.solve(m_cityGraph);
    if (result.isValid()) {
        updateResults(result);
        m_graphView->drawPath(result.path, m_graphView->largeCitiesMode() ? 10 : 200);
    } else {
        showError(result.errorMessage);
    }
}

void MainWindow::on_search_button3_clicked() {
    if (m_cityGraph.isEmpty()) {
        showError("请先生成或加载城市数据");
        return;
    }

    TSPResult result = m_christofidesSolver.solve(m_cityGraph);
    if (result.isValid()) {
        updateResults(result);
        m_graphView->drawPath(result.path, m_graphView->largeCitiesMode() ? 10 : 200);
    } else {
        showError(result.errorMessage);
    }
}

void MainWindow::on_search_button4_clicked() {
    if (m_cityGraph.isEmpty()) {
        showError("请先生成或加载城市数据");
        return;
    }

    TSPResult result = m_tabuSearchSolver.solve(m_cityGraph);
    if (result.isValid()) {
        updateResults(result);
        m_graphView->drawPath(result.path, m_graphView->largeCitiesMode() ? 10 : 200);
    } else {
        showError(result.errorMessage);
    }
}

void MainWindow::on_search_button5_clicked() {
    if (m_cityGraph.isEmpty()) {
        showError("请先生成或加载城市数据");
        return;
    }

    TSPResult result = m_saSolver.solve(m_cityGraph);
    if (result.isValid()) {
        updateResults(result);
        m_graphView->drawPath(result.path, m_graphView->largeCitiesMode() ? 10 : 200);
    } else {
        showError(result.errorMessage);
    }
}

void MainWindow::on_search_button6_clicked() {
    if (m_cityGraph.isEmpty()) {
        showError("请先生成或加载城市数据");
        return;
    }

    TSPResult result = m_gaSolver.solve(m_cityGraph);
    if (result.isValid()) {
        updateResults(result);
        m_graphView->drawPath(result.path, m_graphView->largeCitiesMode() ? 10 : 200);
    } else {
        showError(result.errorMessage);
    }
}

//将结果result更新到ui上
void MainWindow::updateResults(const TSPResult& result) {
    ui->textBrowser_length->setText(QString::number(result.length, 'f', 2));
    ui->textBrowser_time->setText(QString::number(result.timeMs) + " ms");

    QString pathStr;
    for (const auto& city : result.path) {
        pathStr += QString::number(city.id) + " ";
    }
    ui->textBrowser_path->setText(pathStr);
}

void MainWindow::updateCityInfoDisplay() {
    QString pointsStr;
    for (const auto& city : m_cityGraph.cities()) {
        pointsStr += QString("城市%1: (%2, %3)\n")
                         .arg(city.id)
                         .arg(city.pos.x(), 0, 'f', 1)
                         .arg(city.pos.y(), 0, 'f', 1);
    }
    ui->textBrowser_points->setText(pointsStr);
}

void MainWindow::showError(const QString& message) {
    QMessageBox::warning(this, "错误", message);
}




