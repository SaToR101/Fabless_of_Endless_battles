#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QMovie"
#include "QSoundEffect"
#include <QAudioDevice>
#include <QMediaDevices>
#include <QMediaPlayer>
#include <QAudioOutput>
#include<settingscreen.h>
#include <QSettings>
#include "gamewindow.h"
#include "pausewindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , playerMenuMusic(new QMediaPlayer(this))
    , outputMenuMusic(new QAudioOutput(this))
    , playerMenuButton(new QMediaPlayer(this))
    , outputMenuButton(new QAudioOutput(this))
    //, pauseWindow(new PauseWindow(this))
{

    ui->setupUi(this);

    settingsDialog = new SettingScreen(this);
    gameWindow = new GameWindow(this,settingsDialog,nullptr); // Создайте новое игровое окно

    connect(settingsDialog, &SettingScreen::volumeChanged, this, &MainWindow::changeVolume);

    playerMenuMusic->setAudioOutput(outputMenuMusic);
    playerMenuMusic->setSource(QUrl("D:/CourseWork/realisation/CourseWork/sound/menuMusic.mp3"));

    QSettings settings("BSUIR", "Game");
    int savedVolume = settings.value("volume", 50).toInt();
    outputMenuMusic->setVolume(savedVolume / 100.0f);

    playerMenuMusic->setLoops(QSoundEffect::Infinite);
    playerMenuMusic->play();
    playerMenuButton->setAudioOutput(outputMenuButton);
    playerMenuButton->setSource(QUrl("D:/CourseWork/realisation/CourseWork/sound/menuButtonSound1i.mp3"));
    outputMenuButton->setVolume(0.1);

    QMovie *movie = new QMovie("D:/CourseWork/realisation/CourseWork/img/menuBackGround.gif");
    ui->label->setMovie(movie);
    movie->start();

}

MainWindow::~MainWindow()
{
    // Остановить музыку перед удалением объектов
    if (playerMenuMusic) {
        playerMenuMusic->stop();
    }
    // Удаление объектов
    delete playerMenuMusic;      // Удаление медиаплеера для меню
    delete outputMenuMusic;      // Удаление аудиовыхода для меню
    delete playerMenuButton;      // Удаление медиаплеера для кнопки
    delete outputMenuButton;      // Удаление аудиовыхода для кнопки
    delete settingsDialog;        // Удаление диалога настроек
    delete gameWindow;           // Удаление игрового окна
    delete ui;                   // Удаление пользовательского интерфейса
    // Закрытие окна
    close();
}


void MainWindow::changeVolume(int volume) {
    outputMenuMusic->setVolume(volume / 100.0f);
}

void MainWindow::on_BPlay_clicked()

{
    if (playerMenuMusic) {
        playerMenuMusic->stop(); // Останавливаем музыку из главного меню
    }
    playerMenuButton->setSource(QUrl("D:/CourseWork/realisation/CourseWork/sound/menuButtonSound1i.mp3"));
    playerMenuButton->play();
    gameWindow->showFullScreen(); // Отобразите его
    close(); // Закрыть экран настроек, если это необходимо
}

void MainWindow::on_BQuit_clicked(bool checked)
{
    QApplication::quit();
    playerMenuMusic->stop();
    if (!checked) close();
}

void MainWindow::on_BSettings_clicked()
{
    playerMenuButton->setSource(QUrl("D:/CourseWork/realisation/CourseWork/sound/menuButtonSound1i.mp3"));
    playerMenuButton->play();
    settingsDialog->setParent(this);//временное решение
    settingsDialog->move(557,0);
    //settingsDialog->setWindowModality(Qt::ApplicationModal);
    settingsDialog->show();
}

