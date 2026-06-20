#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include  <QMessageBox>
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    serial = new QSerialPort(this);
    scanComports();
    cameraTimer = new QTimer(this);
    connect(cameraTimer, &QTimer::timeout, this, &MainWindow::updateCamera);
    cap.open(0);
    if(cap.isOpened()){
        cameraTimer->start(33);
        qDebug() <<"Camera da san sang";
    }else{
        qDebug() <<"Loi:khong the mo duoc Camera";
    }
    connect(ui->btnConnect, &QPushButton::clicked, this, [=](){
        if (serial->isOpen()){
            serial->close();
            ui->btnConnect->setText("KẾT NỐI");
            ui->cbComPorts->setEnabled(true);
            qDebug() << "Da ngat ket noi cong Serial";
            return;
        }
        QString portName = ui->cbComPorts -> currentText();
        if (portName.isEmpty()){
            QMessageBox::warning(this, QString("Canh bao"), QString("Khong tim thay cong COM nao"));
            return;
        }
        serial->setPortName(portName);
        serial->setBaudRate(QSerialPort::Baud115200);
        serial->setDataBits(QSerialPort::Data8);
        serial->setParity(QSerialPort::NoParity);
        serial->setStopBits(QSerialPort::OneStop);
        serial->setFlowControl(QSerialPort::NoFlowControl);
        if (serial->open(QIODevice::ReadWrite)){
            QMessageBox::information(this,"Thành công", "Đã kết nối thành công");
            ui->btnConnect->setText("NGẮT KẾT NỐI");
            ui->cbComPorts->setEnabled(false);
        } else {
            QMessageBox::critical(this, "Lỗi kết nối", "Không thể mở cổng Com");
        }

    });
  }
void MainWindow::scanComports()
  {
    ui->cbComPorts->clear();
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info :infos){
        ui->cbComPorts->addItem(info.portName());
    }
  }
  void MainWindow::updateCamera(){
      qDebug()<<"Ham dang chay ";
    cv::Mat frame;
      cap.read(frame);
      if(frame.empty())return;
      cv::cvtColor(frame,frame,cv::COLOR_BGR2RGB);
      QImage qImg((const unsigned char*)(frame.data),
        frame.cols,
        frame.rows,
        frame.step,
                  QImage::Format_RGB888);
      ui->cameraScreen->setPixmap(QPixmap::fromImage(qImg).scaled(
          ui->cameraScreen->width(),
          ui->cameraScreen->height(),
          Qt::KeepAspectRatio));

  }
MainWindow::~MainWindow()
{
    if (serial->isOpen()){
        serial->close();

    }
    if (cap.isOpened()){
        cameraTimer->stop();
        cap.release();
    }
    delete ui;
}
