#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QStackedWidget>
#include <QComboBox>
#include <QMessageBox>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    paginas(new QStackedWidget(this))
{
    setWindowTitle("Eren - La Rebelión de los Comuneros");

    setCentralWidget(paginas);

    construirMenu();
}

MainWindow::~MainWindow()
{
}

void MainWindow::construirMenu(){
    QWidget* menu = new QWidget(paginas);

    QVBoxLayout* layout = new QVBoxLayout(menu);

    QLabel* titulo = new QLabel(
        "EREN\nLa Rebelión de los Comuneros", menu);

    titulo->setAlignment(Qt::AlignCenter);

    QLabel* textoDificultad = new QLabel(
        "Selecciona la dificultad", menu);

    textoDificultad->setAlignment(Qt::AlignCenter);

    selectorDificultad = new QComboBox(menu);

    selectorDificultad->addItem(
        "Fácil", static_cast<int>(Dificultad::FACIL));

    selectorDificultad->addItem(
        "Normal", static_cast<int>(Dificultad::NORMAL));

    selectorDificultad->addItem(
        "Difícil", static_cast<int>(Dificultad::DIFICIL));

    selectorDificultad->setCurrentIndex(1);

    QPushButton* botonJugar = new QPushButton("Jugar", menu);
    QPushButton* botonSalir = new QPushButton("Salir", menu);

    layout->setContentsMargins(80, 40, 80, 40);
    layout->setSpacing(15);

    layout->addStretch();
    layout->addWidget(titulo);
    layout->addSpacing(30);
    layout->addWidget(textoDificultad);
    layout->addWidget(selectorDificultad);
    layout->addWidget(botonJugar);
    layout->addWidget(botonSalir);
    layout->addStretch();

    connect(botonJugar, &QPushButton::clicked,
            this, &MainWindow::iniciarPartida);

    connect(botonSalir, &QPushButton::clicked,
            this, &MainWindow::close);

    paginas->addWidget(menu);
}

void MainWindow::iniciarPartida()
{
    if (juego)
        return;

    const Dificultad dificultad =
        static_cast<Dificultad>(
            selectorDificultad->currentData().toInt());

    try
    {
        juego = new Juego(dificultad, paginas);
    }
    catch (const std::runtime_error& error)
    {
        QMessageBox::critical(
            this,
            "Error al iniciar el videojuego",
            QString::fromUtf8(error.what())
            );

        return;
    }

    paginas->addWidget(juego);
    paginas->setCurrentWidget(juego);

    juego->setFocus();
}
