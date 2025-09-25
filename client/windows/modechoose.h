#ifndef MODECHOOSE_H
#define MODECHOOSE_H

#include <QDialog>

namespace Ui {
class ModeChoose;
}

class ModeChoose : public QDialog
{
    Q_OBJECT

public:
    explicit ModeChoose(QWidget *parent = nullptr);
    ~ModeChoose();

    void showInfo(int count);

protected:
    void closeEvent(QCloseEvent* ev);

private:
    Ui::ModeChoose *ui;
};

#endif // MODECHOOSE_H
