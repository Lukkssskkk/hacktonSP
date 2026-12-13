#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "design.h"
#include <QInputDialog>
#include <QStringList>
#include <QMenuBar>

#include "graphics/mindmapnode.h"
#include "graphics/connection.h"

using R = ResourceType;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      scene(new QGraphicsScene(this))
{
    ui->setupUi(this);

    // O arquivo .ui já contém o QGraphicsView. O layout faz ele acompanhar
    // o tamanho da janela, em vez de manter uma geometria fixa.
    auto *layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(ui->graphicsView);

    scene->setSceneRect(-Design::sceneSize/2, -Design::sceneSize/2, Design::sceneSize, Design::sceneSize);
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    ui->graphicsView->setDragMode(QGraphicsView::RubberBandDrag);
    ui->graphicsView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    ui->graphicsView->setBackgroundBrush(
        Design::backgroundBrush()
        );
    setWindowTitle("Base subterrânea — painel de planejamento");
    statusBar()->showMessage(
        "Selecione uma categoria no menu para adicionar um bloco. "
        "Use Conexões > Ligação para conectar dois blocos."
    );
    //UI
    connect(ui->actionliga_ao_2, &QAction::triggered, this, [this] {
        toggleConnectionMode(!connectionMode);
    });
    connect(ui->actionremover_ligacao, &QAction::triggered,this ,[this]{deleteConnection();});

    auto *balanceAction = menuBar()->addAction("Balanço geral");
    connect(balanceAction,&QAction::triggered,this,[this]{
        QStringList rows;
        for(auto type : {R::Energy,R::Water,R::OrganicWaste,R::Worms,R::Mealworms,R::Fish,R::Vegetables,R::Fungi})
            rows << QString("%1: %2 %3").arg(resourceName(type)).arg(simulation.calculateBalance(type)).arg(resourceUnit(type));
        QMessageBox::information(this,"Balanço global",rows.join("\n"));
    });
    resize(1100,750);
    auto *simMenu=menuBar()->addMenu("Simulação");
    connect(simMenu->addAction("Configurar estoque"),&QAction::triggered,this,[this]{
        QStringList names; for(int i=0;i<8;++i) names<<resourceName(static_cast<R>(i));
        bool ok=false; auto name=QInputDialog::getItem(this,"Estoque","Recurso",names,0,false,&ok);
        if(!ok)return; auto type=static_cast<R>(names.indexOf(name));
        double amount=QInputDialog::getDouble(this,"Estoque",name,simulation.stocks.value(type),0,1e9,3,&ok);
        if(ok) simulation.stocks[type]=amount;
    });
    connect(simMenu->addAction("Avançar um dia"),&QAction::triggered,this,[this]{QMessageBox::information(this,"Simulação",simulation.advanceDay());});
    connect(simMenu->addAction("Ver estoques"),&QAction::triggered,this,[this]{QStringList rows; for(int i=0;i<8;++i){auto t=static_cast<R>(i);rows<<QString("%1: %2 %3").arg(resourceName(t)).arg(simulation.stocks.value(t)).arg(resourceUnit(t).section('/',0,0));} QMessageBox::information(this,"Estoques",rows.join("\n"));});
    connect(simMenu->addAction("Remover instalações selecionadas"),&QAction::triggered,this,[this]{firstConnectionNode=nullptr; QList<MindMapNode*> nodes; for(auto *item:scene->selectedItems()) if(auto *n=dynamic_cast<MindMapNode*>(item)) nodes.append(n); for(auto *n:nodes) delete n;});
    connect(simMenu->addAction("Ampliar"),&QAction::triggered,this,[this]{ui->graphicsView->scale(1.2,1.2);});
    connect(simMenu->addAction("Reduzir"),&QAction::triggered,this,[this]{ui->graphicsView->scale(1/1.2,1/1.2);});
    // ENERGIA
    connect(ui->actionadicionar_gerador, &QAction::triggered, this, [this] {
        addNode("Gerador de energia", Design::energy(), {}, {{R::Energy,0}});
    });
    connect(ui->actionadicionar_consumidor, &QAction::triggered, this, [this] {
        addNode("Consumidor de energia", Design::energyConsumer(), {{R::Energy,0}}, {});
    });
    connect(ui->actionver_consumo_total, &QAction::triggered, this, [this] {
        showBalance(ResourceType::Energy);
    });

    // ÁGUA
    connect(ui->actiongerador, &QAction::triggered, this, [this] {
        addNode("Fonte / reservatório de água", Design::water(), {{R::Energy,0}}, {{R::Water,0}});
    });
    connect(ui->actionconsumidor, &QAction::triggered, this, [this] {
        addNode("Consumidor de água", Design::waterConsumer(), {{R::Water,0},{R::Energy,0}}, {});
    });
    connect(ui->actionver_consumo_total_2, &QAction::triggered, this, [this] {
        showBalance(ResourceType::Water);
    });
    connect(ui->actionvolume, &QAction::triggered, this, [this] {
        QMessageBox::information(this,"Água",QString("%1 L").arg(simulation.stocks.value(R::Water)));
    });

    // ANIMAIS
    connect(ui->actionminhocas, &QAction::triggered, this, [this] {
        addNode("Criação de minhocas", Design::worms(), {{R::OrganicWaste,0},{R::Water,0},{R::Energy,0}}, {{R::Worms,0}});
    });
    connect(ui->actiontenebrios, &QAction::triggered, this, [this] {
        addNode("Criação de tenébrios", Design::mealworms(), {{R::Worms,0},{R::Water,0},{R::Energy,0}}, {{R::Mealworms,0}});
    });
    connect(ui->actiontilapias, &QAction::triggered, this, [this] {
        addNode("Tanque de tilápias", Design::fish(), {{R::Mealworms,0},{R::Water,0},{R::Energy,0}}, {{R::Fish,0}});
    });

    // PLANTAÇÃO
    connect(ui->actionfungos, &QAction::triggered, this, [this] {
        addNode("Cultivo de fungos", Design::fungi(), {{R::OrganicWaste,0},{R::Water,0},{R::Energy,0}}, {{R::Fungi,0},{R::OrganicWaste,0}});
    });
    connect(ui->actionhortali_as, &QAction::triggered, this, [this] {
        addNode("Cultivo de hortaliças", Design::plants(), {{R::Water,0},{R::Energy,0}}, {{R::Vegetables,0},{R::OrganicWaste,0}});
    });
}

MainWindow::~MainWindow()
{
    scene->clear();
    delete ui;
}

void MainWindow::addNode(const QString &title, const QColor &color, QList<Resource> consumption, QList<Resource> production)
{
    auto *node = new MindMapNode(title, color);
    for(const auto &r:consumption) node->addConsumption(r.type,r.amount);
    for(const auto &r:production) node->addProduction(r.type,r.amount);
    scene->addItem(node);
    simulation.addInstallation(node);

    // Distribui os novos blocos ao redor do centro da visualização.
    const QPointF center = ui->graphicsView->mapToScene(
        ui->graphicsView->viewport()->rect().center()
    );
    const qreal offset = (nodeCounter % 6) * Design::spacing;
    node->setPos(center + QPointF(offset, offset));
    ++nodeCounter;

    connect(node, &MindMapNode::clicked,
            this, &MainWindow::handleNodeClicked);
    statusBar()->showMessage("Bloco criado: " + title, 3000);
}

void MainWindow::toggleConnectionMode(bool enabled)
{
    connectionMode = enabled;
    firstConnectionNode = nullptr;

    if (connectionMode) {
        ui->actionliga_ao_2->setText("Cancelar ligação");
        statusBar()->showMessage(
            "Modo ligação: clique no primeiro bloco e depois no segundo."
        );
    } else {
        ui->actionliga_ao_2->setText("ligação");
        statusBar()->showMessage("Modo de ligação desativado.", 3000);
    }
}
void MainWindow::deleteConnection()
{
    QList<QGraphicsItem*> selecionados =
        scene->selectedItems();

    for (QGraphicsItem *item : selecionados) {
        if (auto ligacao = dynamic_cast<Connection*>(item)) {
            scene->removeItem(ligacao);
            delete ligacao;
        }
    }
}
void MainWindow::handleNodeClicked(MindMapNode *node)
{
    if (!connectionMode)
        return;

    if (!firstConnectionNode) {
        firstConnectionNode = node;
        statusBar()->showMessage(
            "Primeiro bloco selecionado. Agora clique no bloco de destino."
        );
        return;
    }

    if (firstConnectionNode == node) {
        statusBar()->showMessage(
            "Escolha um bloco diferente para criar a ligação.", 3000
        );
        return;
    }

    createConnection(firstConnectionNode, node);
    firstConnectionNode = nullptr;

}

void MainWindow::createConnection(MindMapNode *a, MindMapNode *b)
{
    QList<ResourceType> types;
    QStringList labels;
    for(const auto &out:a->production()) for(const auto &in:b->consumption())
        if(out.type==in.type && !types.contains(out.type)) { types.append(out.type); labels.append(resourceName(out.type)); }
    if(types.isEmpty()){ statusBar()->showMessage("Não há recurso compatível entre os blocos.",3000); return; }
    bool ok=false;
    QString label=QInputDialog::getItem(this,"Ligação","Recurso:",labels,0,false,&ok);
    if(!ok) return;
    auto *connection = new Connection(a,b,types.at(labels.indexOf(label)));
    scene->addItem(connection);
    connection->updatePosition();
    statusBar()->showMessage("Ligação criada.",3000);
}

void MainWindow::showNotImplemented(const QString &feature)
{
    QMessageBox::information(
        this,
        "Recurso em desenvolvimento",
        feature + " será implementado em uma próxima etapa."
    );
}

void MainWindow::showBalance(ResourceType type){
    QString unit=resourceUnit(type);
    QMessageBox::information(this,resourceName(type),QString("Produção: %1 %4\nConsumo: %2 %4\nSaldo: %3 %4").arg(simulation.calculateProduction(type)).arg(simulation.calculateConsumption(type)).arg(simulation.calculateBalance(type)).arg(unit));
}
