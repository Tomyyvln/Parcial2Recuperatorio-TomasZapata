#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTcpSocket>
#include <qcustomplot.h>
#include "BibliotecaTomasZapata.h"


#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    QTcpSocket socket;
public slots:
    void conectar();
    void solicitardatos();
   // void CrearGrafico();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
