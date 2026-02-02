#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <climits>
//#include <algorithm>
#include <queue>  // Add this line

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupUI();
    connectSignalsSlots();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI()
{
    // Set window title
    setWindowTitle("Dijkstra's Algorithm Visualization");
    resize(1000, 800);

    // Set up Graphics View
    scene = new QGraphicsScene(this);
    graphicsView = ui->graphicsView; // Assuming you've added a QGraphicsView in the .ui file
    graphicsView->setScene(scene);
    graphicsView->setMinimumSize(800, 600);
    scene->setSceneRect(0, 0, 780, 580);

    // Initialize UI components (these should be added in the .ui file)
    stationInput = ui->stationInput;
    addStationButton = ui->addStationButton;

    sourceInput = ui->sourceInput;
    destinationInput = ui->destinationInput;
    weightInput = ui->weightInput;
    addRouteButton = ui->addRouteButton;

    startStationInput = ui->startStationInput;
    runButton = ui->runButton;
    clearButton = ui->clearButton;

    outputArea = ui->outputArea;
    outputArea->setReadOnly(true);
}

void MainWindow::connectSignalsSlots()
{
    // Connect signals and slots
    connect(addStationButton, &QPushButton::clicked, this, &MainWindow::addStation);
    connect(addRouteButton, &QPushButton::clicked, this, &MainWindow::addRoute);
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runDijkstra);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearAll);
}

void MainWindow::addStation()
{
    bool ok;
    int id = stationInput->text().toInt(&ok);

    if (!ok) {
        QMessageBox::warning(this, "Error", "Please enter a valid station ID");
        return;
    }

    // Check if station already exists
    for (const auto& station : stations) {
        if (station.id == id) {
            QMessageBox::warning(this, "Error", "Station ID already exists");
            return;
        }
    }

    // Generate random position for the station
    qreal x = 50 + (rand() % 700);
    qreal y = 50 + (rand() % 500);

    // Create station visualization
    QGraphicsEllipseItem* stationItem = scene->addEllipse(x - 20, y - 20, 40, 40, QPen(Qt::black), QBrush(Qt::blue));

    // Add station ID label
    QGraphicsTextItem* label = scene->addText(QString::number(id));
    label->setPos(x - 10, y - 10);
    label->setDefaultTextColor(Qt::white);

    Station station = { id, stationItem, label, x, y };
    stations.push_back(station);
    adjacencyList[id] = std::vector<std::pair<int, int>>();

    stationInput->clear();
    outputArea->append(QString("Added station %1").arg(id));
}

void MainWindow::addRoute()
{
    bool ok1, ok2, ok3;
    int from = sourceInput->text().toInt(&ok1);
    int to = destinationInput->text().toInt(&ok2);
    int weight = weightInput->text().toInt(&ok3);

    if (!ok1 || !ok2 || !ok3 || weight <= 0) {
        QMessageBox::warning(this, "Error", "Please enter valid station IDs and positive energy cost");
        return;
    }

    // Check if both stations exist
    Station* fromStation = nullptr;
    Station* toStation = nullptr;

    for (auto& station : stations) {
        if (station.id == from) fromStation = &station;
        if (station.id == to) toStation = &station;
    }

    if (!fromStation || !toStation) {
        QMessageBox::warning(this, "Error", "Both station IDs must exist");
        return;
    }

    // Draw line between stations
    QGraphicsLineItem* line = scene->addLine(fromStation->x, fromStation->y,
                                             toStation->x, toStation->y,
                                             QPen(Qt::black, 2));

    // Add weight label at midpoint
    QPointF midPoint = calculateLabelPosition(QPointF(fromStation->x, fromStation->y),
                                              QPointF(toStation->x, toStation->y));
    QGraphicsTextItem* weightLabel = scene->addText(QString::number(weight));
    weightLabel->setPos(midPoint);
    weightLabel->setDefaultTextColor(Qt::red);

    Route route = { from, to, weight, line, weightLabel };
    routes.push_back(route);

    // Add to adjacency list (bidirectional)
    adjacencyList[from].push_back(std::make_pair(to, weight));
    adjacencyList[to].push_back(std::make_pair(from, weight));

    sourceInput->clear();
    destinationInput->clear();
    weightInput->clear();

    outputArea->append(QString("Added route: %1 → %2 (Energy: %3)").arg(from).arg(to).arg(weight));
}

QPointF MainWindow::calculateLabelPosition(const QPointF& start, const QPointF& end)
{
    QLineF line(start, end);
    QPointF midpoint = (start + end) / 2;

    // Calculate perpendicular offset
    QLineF normal = line.normalVector();
    normal.setLength(20);

    return midpoint + QPointF(normal.dx(), normal.dy());
}

void MainWindow::runDijkstra()
{
    bool ok;
    int source = startStationInput->text().toInt(&ok);

    if (!ok) {
        QMessageBox::warning(this, "Error", "Please enter a valid source station ID");
        return;
    }

    // Check if source station exists
    bool sourceExists = false;
    for (const auto& station : stations) {
        if (station.id == source) {
            sourceExists = true;
            break;
        }
    }

    if (!sourceExists) {
        QMessageBox::warning(this, "Error", "Source station does not exist");
        return;
    }

    // Dijkstra's algorithm
    std::vector<int> distances(stations.size(), INT_MAX);
    std::map<int, int> idToIndex;
    for (size_t i = 0; i < stations.size(); i++) {
        idToIndex[stations[i].id] = i;
    }

    int sourceIndex = idToIndex[source];
    distances[sourceIndex] = 0;

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    pq.push(std::make_pair(0, source));

    while (!pq.empty()) {
        int currentStation = pq.top().second;
        int currentIndex = idToIndex[currentStation];
        pq.pop();

        for (const auto& route : adjacencyList[currentStation]) {
            int adjacent = route.first;
            int weight = route.second;
            int adjacentIndex = idToIndex[adjacent];

            if (distances[adjacentIndex] > distances[currentIndex] + weight) {
                distances[adjacentIndex] = distances[currentIndex] + weight;
                pq.push(std::make_pair(distances[adjacentIndex], adjacent));
            }
        }
    }

    visualizeDijkstra(source, distances);

    // Display results in output area
    outputArea->clear();
    outputArea->append(QString("Minimum energy paths from station %1:").arg(source));
    outputArea->append("Station \tMinimum Energy Required");
    outputArea->append("--------------------------------");

    for (size_t i = 0; i < stations.size(); i++) {
        if (distances[i] == INT_MAX) {
            outputArea->append(QString("%1 \t\t Unreachable").arg(stations[i].id));
        }
        else {
            outputArea->append(QString("%1 \t\t %2").arg(stations[i].id).arg(distances[i]));
        }
    }
}

void MainWindow::visualizeDijkstra(int source, const std::vector<int>& distances)
{
    // Reset all stations to default color
    for (auto& station : stations) {
        station.item->setBrush(QBrush(Qt::blue));
    }

    // Find source station and color it green
    for (auto& station : stations) {
        if (station.id == source) {
            station.item->setBrush(QBrush(Qt::green));
            break;
        }
    }

    // Color unreachable stations red
    for (size_t i = 0; i < stations.size(); i++) {
        if (distances[i] == INT_MAX && stations[i].id != source) {
            stations[i].item->setBrush(QBrush(Qt::red));
        }
    }
}

void MainWindow::clearAll()
{
    // Clear all graphics items
    scene->clear();

    // Clear data structures
    stations.clear();
    routes.clear();
    adjacencyList.clear();

    // Clear output
    outputArea->clear();
    outputArea->append("All data cleared.");
}
