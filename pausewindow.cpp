#include "pausewindow.h"
#include "ui_pausewindow.h"
#include <QFontDatabase>
#include <QFont>
#include <settingscreen.h>
#include <mainwindow.h>

PauseWindow::PauseWindow(GameWindow *gameWindow, MainWindow *mainMenu,SettingScreen *settingsDialog, QWidget *parent)
    : QDialog(parent)
    ,ui(new Ui::PauseWindow)
    ,settingsDialog(settingsDialog)
    ,mainMenu(mainMenu)
    ,gameWindow(gameWindow)


{
    ui->setupUi(this);
    setWindowModality(Qt::ApplicationModal);
    //settingsDialog = new SettingScreen(this);

    int fontId = QFontDatabase::addApplicationFont(":/fonts/fibberish.ttf");
    QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont pixelFont(family);
    pixelFont.setPointSize(24);

    //setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint );
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setFixedSize(800, 1080);

}

PauseWindow::~PauseWindow() {
    delete ui;
    delete settingsDialog;
}

void PauseWindow::on_BQuitPause_clicked()
{
    QApplication::quit();
}

void PauseWindow::on_BSettingsPause_clicked()
{
    //settingsDialog->setWindowModality(Qt::ApplicationModal);
    //settingsDialog->show();

    settingsDialog->setParent(this);//временное решение
    settingsDialog->move(0,0);
    settingsDialog->setWindowModality(Qt::ApplicationModal); // Устанавливаем модальность
    settingsDialog->show(); // Открываем как модальное окно
}

void PauseWindow::on_BMainMenuPause_clicked()
{
    //MainWindow *newMainMenu = new MainWindow(); // Если нужно, передайте параметры
    //newMainMenu->showFullScreen(); // Показ нового главного меню
    mainMenu->showFullScreen(); // Показ нового главного меню
    this->close(); // Закрытие окна паузы
    gameWindow->close();

}

