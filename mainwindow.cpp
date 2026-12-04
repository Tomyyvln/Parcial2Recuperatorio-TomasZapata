#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "qcustomplot.h"

QVector<double> bytesToDoubles(QByteArray bytes)
{
    const int count = bytes.size() / static_cast<int>(sizeof(double));
    QVector<double> result(count);
    if( count > 0 )
        std::memcpy(result.data(), bytes.constData(), count * sizeof(double));
    return result;
}
QByteArray doublesToBytes(double values)
{
    const int byteCount = static_cast<int>(sizeof(double));
    QByteArray result(byteCount, Qt::Uninitialized); // Avoids zero-filling before overwrite
    if (byteCount > 0)
        std::memcpy(result.data(), &values, byteCount);
    return result;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->solicitar->setEnabled(false);
     connect(ui->conectar, &QPushButton::clicked, this, &MainWindow::conectar);
    connect(ui->solicitar, &QPushButton::clicked, this, &MainWindow::solicitardatos);
}

void MainWindow::conectar(){
    QString IP = ui->Addresserver->text().trimmed();
    QString PuertoStr = ui->port->text().trimmed();

    quint16 Puerto = PuertoStr.toUShort();

    socket.connectToHost(IP, Puerto);


    if(socket.waitForConnected(10000)){

        ui->conectar->setStyleSheet("background-color: green; color: white;");

    } else {
        ui->conectar->setStyleSheet("background-color: red; color: white;");

        qDebug() << "Hubo un error en la conexion y se aborto el enlace:" << socket.errorString();
    }
    ui->solicitar->setEnabled(true);
}
void MainWindow::solicitardatos(){

    if(socket.state() != QAbstractSocket::ConnectedState){
        qDebug() << "No se puede solicitar los registros ya que no hay una conexion establecida";
        return;
    }

    double dato = ui->CantDatos->text().toDouble();
    QByteArray trama = doublesToBytes(dato);
    socket.write(trama);

    if (socket.waitForReadyRead(5000)) {
        int cant=ui->CantDatos->text().toInt();
        int tamano=(cant*3)+3;
        QByteArray respuesta = socket.readAll();
        QVector<double>datos(tamano);
        datos=bytesToDoubles(respuesta);
        qDebug() <<"respuesta:"<< datos;
        double tensionRMS=datos[0];
        double corrienteRMS=datos[1];
        double phi=datos[2];
        QVector<double> tiempo(cant);
        QVector<double> tension(cant);
        QVector<double> corriente(cant);
        QVector<double> Potencia(cant);
        for(int i=0; i<cant; i++){
            tiempo[i] = datos[3+i];
            tension[i] = datos[3+cant+i];
            corriente[i] = datos[3+(2*cant)+i];
            Potencia[i] = tension[i]*corriente[i];
        }
        ui->grafica1->clearGraphs();
        ui->grafica1->addGraph();
        ui->grafica1->addGraph();
        ui->grafica1->graph(0)->setPen(QPen(Qt::blue));
        ui->grafica1->graph(1)->setPen(QPen(Qt::red));
        ui->grafica1->graph(0)->setData(tiempo, tension);
        ui->grafica1->graph(1)->setData(tiempo, corriente);
        ui->grafica1->rescaleAxes();
        ui->grafica1->replot();

        ui->grafica2->clearGraphs();
        ui->grafica2->addGraph();
        ui->grafica2->graph(0)->setPen(QPen(Qt::darkGreen));
        ui->grafica2->graph(0)->setData(tiempo, Potencia);
        ui->grafica2->rescaleAxes();
        ui->grafica2->replot();

        double area = 0.0;
        area = std::fabs(calcularIntegralTrapecio(tiempo.data(), Potencia.data(), cant, tiempo[0], tiempo[cant-1]));
        QString texto=QString::number(area);
        QString texto2="energia Consumida [w/s]";
        ui->debug->append(texto2);
        ui->debug->append(texto);
        double eAprox  = std::fabs(tensionRMS * corrienteRMS * std::cos(phi) * (tiempo[0] - tiempo[cant-1]));
        double error   = (std::fabs(area - eAprox) / std::fabs(area)) * 100.0;
        ui->debug->append("energia Aprox:");
        ui->debug->append(QString::number(eAprox));
        ui->debug->append("Error relativo:");
        ui->debug->append(QString::number(error) + " %");


    } else {
        QMessageBox::warning(this, "Timeout", "El servidor no respondió a tiempo.");
    }

};

MainWindow::~MainWindow()
{
    delete ui;
}
