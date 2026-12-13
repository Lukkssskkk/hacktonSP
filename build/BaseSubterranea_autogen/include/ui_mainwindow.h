/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionadicionar_gerador;
    QAction *actionadicionar_consumidor;
    QAction *actionver_consumo_total;
    QAction *actiongerador;
    QAction *actionconsumidor;
    QAction *actionver_consumo_total_2;
    QAction *actionvolume;
    QAction *actionminhocas;
    QAction *actiontenebrios;
    QAction *actiontilapias;
    QAction *actionfungos;
    QAction *actionhortali_as;
    QAction *actionliga_ao_2;
    QAction *actionremover_ligacao;
    QWidget *centralwidget;
    QGraphicsView *graphicsView;
    QMenuBar *menubar;
    QMenu *menu0;
    QMenu *menu1;
    QMenu *menu2;
    QMenu *menu3;
    QMenu *menu4;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(785, 491);
        actionadicionar_gerador = new QAction(MainWindow);
        actionadicionar_gerador->setObjectName("actionadicionar_gerador");
        actionadicionar_consumidor = new QAction(MainWindow);
        actionadicionar_consumidor->setObjectName("actionadicionar_consumidor");
        actionver_consumo_total = new QAction(MainWindow);
        actionver_consumo_total->setObjectName("actionver_consumo_total");
        actiongerador = new QAction(MainWindow);
        actiongerador->setObjectName("actiongerador");
        actionconsumidor = new QAction(MainWindow);
        actionconsumidor->setObjectName("actionconsumidor");
        actionver_consumo_total_2 = new QAction(MainWindow);
        actionver_consumo_total_2->setObjectName("actionver_consumo_total_2");
        actionvolume = new QAction(MainWindow);
        actionvolume->setObjectName("actionvolume");
        actionminhocas = new QAction(MainWindow);
        actionminhocas->setObjectName("actionminhocas");
        actiontenebrios = new QAction(MainWindow);
        actiontenebrios->setObjectName("actiontenebrios");
        actiontilapias = new QAction(MainWindow);
        actiontilapias->setObjectName("actiontilapias");
        actionfungos = new QAction(MainWindow);
        actionfungos->setObjectName("actionfungos");
        actionhortali_as = new QAction(MainWindow);
        actionhortali_as->setObjectName("actionhortali_as");
        actionliga_ao_2 = new QAction(MainWindow);
        actionliga_ao_2->setObjectName("actionliga_ao_2");
        actionremover_ligacao = new QAction(MainWindow);
        actionremover_ligacao->setObjectName("actionremover_ligacao");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        graphicsView = new QGraphicsView(centralwidget);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(-10, 0, 811, 521));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menu0 = new QMenu(menubar);
        menu0->setObjectName("menu0");
        menu1 = new QMenu(menubar);
        menu1->setObjectName("menu1");
        menu2 = new QMenu(menubar);
        menu2->setObjectName("menu2");
        menu3 = new QMenu(menubar);
        menu3->setObjectName("menu3");
        menu4 = new QMenu(menubar);
        menu4->setObjectName("menu4");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menu0->menuAction());
        menubar->addAction(menu1->menuAction());
        menubar->addAction(menu2->menuAction());
        menubar->addAction(menu3->menuAction());
        menubar->addAction(menu4->menuAction());
        menu0->addAction(actionadicionar_gerador);
        menu0->addAction(actionadicionar_consumidor);
        menu0->addAction(actionver_consumo_total);
        menu1->addAction(actiongerador);
        menu1->addAction(actionconsumidor);
        menu1->addAction(actionver_consumo_total_2);
        menu1->addAction(actionvolume);
        menu2->addAction(actionminhocas);
        menu2->addAction(actiontenebrios);
        menu2->addAction(actiontilapias);
        menu3->addAction(actionfungos);
        menu3->addAction(actionhortali_as);
        menu4->addAction(actionliga_ao_2);
        menu4->addAction(actionremover_ligacao);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        actionadicionar_gerador->setText(QCoreApplication::translate("MainWindow", "Gerador", nullptr));
        actionadicionar_consumidor->setText(QCoreApplication::translate("MainWindow", "Consumidor", nullptr));
        actionver_consumo_total->setText(QCoreApplication::translate("MainWindow", "Balan\303\247o", nullptr));
        actiongerador->setText(QCoreApplication::translate("MainWindow", "Fonte", nullptr));
        actionconsumidor->setText(QCoreApplication::translate("MainWindow", "Consumidor", nullptr));
        actionver_consumo_total_2->setText(QCoreApplication::translate("MainWindow", "Balan\303\247o", nullptr));
        actionvolume->setText(QCoreApplication::translate("MainWindow", "Estoque", nullptr));
        actionminhocas->setText(QCoreApplication::translate("MainWindow", "Minhocas", nullptr));
        actiontenebrios->setText(QCoreApplication::translate("MainWindow", "Ten\303\251brios", nullptr));
        actiontilapias->setText(QCoreApplication::translate("MainWindow", "Til\303\241pias", nullptr));
        actionfungos->setText(QCoreApplication::translate("MainWindow", "Fungos", nullptr));
        actionhortali_as->setText(QCoreApplication::translate("MainWindow", "Hortali\303\247as", nullptr));
        actionliga_ao_2->setText(QCoreApplication::translate("MainWindow", "Liga\303\247\303\243o", nullptr));
        actionremover_ligacao->setText(QCoreApplication::translate("MainWindow", "Remover liga\303\247\303\243o", nullptr));
        menu0->setTitle(QCoreApplication::translate("MainWindow", "Energia", nullptr));
        menu1->setTitle(QCoreApplication::translate("MainWindow", "\303\201gua", nullptr));
        menu2->setTitle(QCoreApplication::translate("MainWindow", "Animais", nullptr));
        menu3->setTitle(QCoreApplication::translate("MainWindow", "Planta\303\247\303\243o", nullptr));
        menu4->setTitle(QCoreApplication::translate("MainWindow", "Conex\303\265es", nullptr));
        (void)MainWindow;
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
