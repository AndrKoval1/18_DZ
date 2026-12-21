#include "mainwindow.h"
#include <QPainter>
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {
    rectPos = QPoint(200, 150);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
}

void CanvasWidget::setRectPos(const QPoint &pos) {
    rectPos = pos;
    update();
}

void CanvasWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(QBrush(QColor(100, 149, 237)));

    int x = rectPos.x() - rectWidth / 2;
    int y = rectPos.y() - rectHeight / 2;
    painter.drawRect(x, y, rectWidth, rectHeight);
}

void CanvasWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        setRectPos(event->pos());
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Прямоугольник с сохранением");
    resize(600, 450);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    canvas = new CanvasWidget(this);
    mainLayout->addWidget(canvas, 1);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    btnSave = new QPushButton("Сохранить", this);
    btnLoad = new QPushButton("Загрузить", this);

    buttonLayout->addWidget(btnSave);
    buttonLayout->addWidget(btnLoad);
    mainLayout->addLayout(buttonLayout);

    setCentralWidget(centralWidget);

    connect(btnSave, &QPushButton::clicked, this, &MainWindow::saveToFile);
    connect(btnLoad, &QPushButton::clicked, this, &MainWindow::loadFromFile);
}

MainWindow::~MainWindow() {}

void MainWindow::saveToFile() {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи!");
        return;
    }

    QTextStream out(&file);
    QPoint pos = canvas->getRectPos();
    out << pos.x() << " " << pos.y();
    file.close();

    QMessageBox::information(this, "Успех", "Положение сохранено в файл " + fileName);
}

void MainWindow::loadFromFile() {
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Файл сохранения не найден! Сначала сохраните положение.");
        return;
    }

    QTextStream in(&file);
    int x, y;
    in >> x >> y;

    if (in.status() == QTextStream::Ok) {
        canvas->setRectPos(QPoint(x, y));
    } else {
        QMessageBox::warning(this, "Ошибка", "Некорректные данные в файле.");
    }

    file.close();
}