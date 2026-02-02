# BTL — Dijkstra Visualization (Qt Widgets)

A simple **Qt Widgets** app to visualize **Dijkstra’s algorithm** on a weighted (undirected) graph.
You can add **stations (nodes)**, add **routes (edges)** with positive weights, then run Dijkstra from a start station to see the **minimum cost** to every station.

## Features

- Add stations by integer ID (shown on a `QGraphicsView` canvas)
- Add routes between two stations with a positive weight
- Run Dijkstra from a start station and display results in `outputArea`
- Node colors:
  - Green: start station
  - Red: unreachable stations
  - Blue: all others
- Clear everything with **CLEAR**

## Requirements

- Qt 6 (Qt Widgets)
- A compiler kit (MinGW or MSVC)
- Recommended: Qt Creator

## Build & Run (recommended)

1. Open the project in **Qt Creator**.
2. Configure a Kit (MinGW/MSVC).
3. Build and Run.

## How to use

1. Enter a station ID → click **ADD STATION**
2. Enter `source`, `destination`, `weight` (weight > 0) → click **ADD ROUTE**
3. Enter start station ID → click **RUN**
4. Click **CLEAR** to reset
