#ifndef JOINGAME_H
#define JOINGAME_H

#include <QDialog>
namespace Ui{
    class JoinGame;
}
class JoinGame : public QDialog
    {
        Q_OBJECT

 public:
        JoinGame(QWidget *parent = nullptr);
        ~JoinGame();

        QString getUsername() const;
        QString getGameCode() const;

private:
        Ui::JoinGame *ui;
};

#endif // JOINGAME_H
