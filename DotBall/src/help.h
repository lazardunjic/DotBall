#ifndef HELP_H
#define HELP_H

#include <QDialog>
QT_BEGIN_NAMESPACE
namespace Ui {
class Help;
}
QT_END_NAMESPACE

class Help : public QDialog {
    Q_OBJECT

public:
    explicit Help(QWidget *parent = nullptr);
    ~Help();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Ui::Help *ui;
};

#endif // HELP_H
