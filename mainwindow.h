#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QPoint>
#include <QPushButton>

class CanvasWidget : public QWidget {
    Q_OBJECT
public:
    explicit CanvasWidget(QWidget *parent = nullptr);

    QPoint getRectPos() const { return rectPos; }
    void setRectPos(const QPoint &pos);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QPoint rectPos;
    const int rectWidth = 100;
    const int rectHeight = 60;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void saveToFile();
    void loadFromFile();

private:
    CanvasWidget *canvas;
    QPushButton *btnSave;
    QPushButton *btnLoad;
    const QString fileName = "rect_pos.txt";
};

#endif // MAINWINDOW_H
