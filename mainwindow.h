#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "simulation/simulation.h"
#include <QGraphicsScene>
#include <QAction>
#include <QColor>
#include <QGraphicsView>
#include <QMessageBox>
#include <QPainter>
#include <QStatusBar>
#include <QVBoxLayout>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MindMapNode;
class Connection;
class QColor;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    MindMapNode *firstConnectionNode = nullptr;
    bool connectionMode = false;
    int nodeCounter = 0;

    Simulation simulation;
    void addNode(const QString &title, const QColor &color, QList<Resource> consumption, QList<Resource> production);
    void showBalance(ResourceType type);
    void handleNodeClicked(MindMapNode *node);
    void createConnection(MindMapNode *a, MindMapNode *b);
    void deleteConnection();
    void showNotImplemented(const QString &feature);
    //void showallthings();
    //void showwaterconsume();
    //void showvolume();

private slots:
    void toggleConnectionMode(bool enabled);
};

#endif // MAINWINDOW_H
