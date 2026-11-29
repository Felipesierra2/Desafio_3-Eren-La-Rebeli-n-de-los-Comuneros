#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Juego.h"
#include <QMainWindow>

class QStackedWidget;
class QComboBox;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QStackedWidget* paginas;
    QComboBox* selectorDificultad;
    Juego* juego = nullptr;

    void construirMenu();
    void iniciarPartida();
};

#endif
