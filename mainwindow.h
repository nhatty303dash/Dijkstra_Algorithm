#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QGroupBox>
#include <vector>
#include <map>
#include <cmath>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
private slots:
    void addStation();
    void addRoute();
    void runDijkstra();
    void clearAll();
private:
    Ui::MainWindow *ui;
    // Graph data structures
    struct Station {
        int id;
        QGraphicsEllipseItem* item;
        QGraphicsTextItem* label;
        qreal x, y;
    };
    struct Route {
        int from;
        int to;
        int weight;
        QGraphicsLineItem* line;
        QGraphicsTextItem* label;
    };
    std::vector<Station> stations;
    std::vector<Route> routes;
    std::map<int, std::vector<std::pair<int, int>>> adjacencyList;
    // UI Components
    QGraphicsScene* scene;
    QGraphicsView* graphicsView;
    QLineEdit* stationInput;
    QPushButton* addStationButton;
    QLineEdit* sourceInput;
    QLineEdit* destinationInput;
    QLineEdit* weightInput;
    QPushButton* addRouteButton;
    QLineEdit* startStationInput;
    QPushButton* runButton;
    QPushButton* clearButton;
    QTextEdit* outputArea;
    void setupUI();
    void connectSignalsSlots();
    void visualizeDijkstra(int source, const std::vector<int>& distances);
    QPointF calculateLabelPosition(const QPointF& start, const QPointF& end);
};

#endif // MAINWINDOW_H
