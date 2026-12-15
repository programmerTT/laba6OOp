#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QToolBar>
#include <QToolButton>
#include <QStyle>
#include "paintarea.h"
#include <QFileDialog>
#include <QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    PaintArea *paintArea = new PaintArea(this);
    setCentralWidget(paintArea);
    // Задаем начальный размер окна
    resize(800, 600);
    QToolBar *toolBar = addToolBar(tr("Main Toolbar"));
    QToolButton *toolBtn = new QToolButton(this);
    toolBtn->setIcon(QIcon(":/ico/184.png"));
    toolBtn->setToolTip(tr("Квадрат")); // Установить подсказку
    toolBar->addWidget(toolBtn);
    connect(toolBtn , &QToolButton::clicked, this, [paintArea](){
        paintArea->SetTool(ShapeType::Square);
    });

    QToolButton *CicrcletoolBtn = new QToolButton(this);
    CicrcletoolBtn->setIcon(QIcon(":/ico/182.png"));
    CicrcletoolBtn->setToolTip(tr("Круг"));
    toolBar->addWidget(CicrcletoolBtn);
    connect(CicrcletoolBtn, &QToolButton::clicked, this, [paintArea](){
        paintArea->SetTool(ShapeType::Circle);
    });

    QToolButton *TriangletoolBtn = new QToolButton(this);
    TriangletoolBtn->setIcon(QIcon(":/ico/triangle_icon_144069.png"));
    TriangletoolBtn->setToolTip(tr("Треугольник"));
    toolBar->addWidget(TriangletoolBtn);
    connect(TriangletoolBtn, &QToolButton::clicked, this, [paintArea](){
        paintArea->SetTool(ShapeType::Triangle);
    });

    QToolButton *ColorBTN = new QToolButton(this);
    ColorBTN->setIcon(QIcon(":/ico/color.png"));
    ColorBTN->setToolTip(tr("Изменить цвет"));
    toolBar->addWidget(ColorBTN);
    connect(ColorBTN, &QToolButton::clicked, this, [paintArea](){
        paintArea->SetColor();
    });
    QToolButton *groupBtn = new QToolButton(this);
    groupBtn->setIcon(QIcon(":/ico/group.png"));
    groupBtn->setToolTip(tr("создать группу"));
    toolBar->addWidget(groupBtn);
    connect(groupBtn, &QToolButton::clicked, this, [paintArea](){
        paintArea->CreateGroup();
    });
    QToolButton *ungroupBtn = new QToolButton(this);
    ungroupBtn->setIcon(QIcon(":/ico/ungroup.png"));
    ungroupBtn->setToolTip(tr("разгруппировка"));
    toolBar->addWidget(ungroupBtn);
    connect(ungroupBtn, &QToolButton::clicked, this, [paintArea](){
        paintArea->UnGroup();
    });
    QToolButton *save = new QToolButton(this);
    save->setIcon(QIcon(":/ico/save.png"));
    save->setToolTip(tr("сохр"));
    toolBar->addWidget(save);
    connect(save, &QToolButton::clicked,this, [paintArea,this]()
    {
        QString path = QFileDialog::getSaveFileName(
            this,
            "Сохранить рисунок",
            "",
            "JSON Files (*.json)"
            );

        if (path.isEmpty())
            return;
        if (!paintArea->save(path) && !path.isEmpty()) {
            QMessageBox::warning(this, "Ошибка","Не удалось сохранить файл");
        }
    });

    QToolButton *loadBtn = new QToolButton(this);
    loadBtn->setIcon(QIcon(":/ico/load.png"));
    loadBtn->setToolTip(tr("загрузить"));
    toolBar->addWidget(loadBtn);
    connect(loadBtn, &QToolButton::clicked, this, [paintArea,this](){
        QString fileName = QFileDialog::getOpenFileName(
            this,
            "Открыть рисунок",
            "",
            "JSON files (*.json)"
            );

        if (fileName.isEmpty())
            return;

        if (!paintArea->load(fileName)) {
            QMessageBox::warning(
                this,
                "Ошибка",
                "Не удалось загрузить файл."
                );
        }
    });
}


MainWindow::~MainWindow()
{
    delete ui;
}


