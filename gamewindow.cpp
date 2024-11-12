#include "gamewindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QScreen>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QDebug>
#include "pausewindow.h"

GameWindow::GameWindow(MainWindow *mainMenu, SettingScreen *settingsDialog, QWidget *parent)
    : QWidget(parent),
    mainMenu(mainMenu),
    settingsDialog(settingsDialog)
    //pauseWindow(new PauseWindow(this, this)) // Создаем окно паузы
{
    pauseWindow = new PauseWindow(this,mainMenu,settingsDialog,this);


    setWindowTitle("Game Window");
    //setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::FramelessWindowHint);

    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    setGeometry(screenGeometry); // Устанавливаем окно на весь экран

    QLabel *label = new QLabel("Welcome to the Game!", this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(label);
    setLayout(layout);
}

GameWindow::~GameWindow() {
    // Деструктор для корректного удаления pauseWindow
    delete pauseWindow; // Освобождаем память, занимаемую pauseWindow
}


void GameWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        openPauseWindow();
    }
}

void GameWindow::openPauseWindow() {
    pauseWindow->setWindowModality(Qt::ApplicationModal);
    pauseWindow->show();
}
