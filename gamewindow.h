#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include "pausewindow.h" // Подключение заголовка PauseWindow
#include <settingscreen.h>

class MainWindow;

class GameWindow : public QWidget {
    Q_OBJECT

public:
    ~GameWindow(); // Деструктор
    explicit GameWindow(MainWindow *mainMenu, SettingScreen *settingsDialog, QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void openPauseWindow();

private:
    PauseWindow *pauseWindow; // Указатель на окно паузы
    MainWindow *mainMenu;
    SettingScreen *settingsDialog;
};

#endif // GAMEWINDOW_H
