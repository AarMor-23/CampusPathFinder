CampusPathFinder
CampusPathFinder is a C++ application that calculates the shortest walking or driving path between two points on a university campus using Dijkstra's algorithm.
Overview
This program processes .osm (OpenStreetMap) files to extract nodes and edges representing real-world locations and paths. It builds a graph from the parsed data and computes the optimal route using Dijkstra's algorithm.
The project is written in C++ and includes tools for parsing XML data, building and traversing graphs, and interacting with the user via terminal.
Key Features
Implements Dijkstra’s shortest path algorithm in C++
Parses .osm map files using TinyXML2
Builds a custom graph structure based on map data
Allows terminal-based selection of start and end points
Supports both interactive and automated testing modes
Building the Project
To build the project, open a terminal in the project directory and run:
  Command : make 

To clean up compiled files:

  Command : make clean

Once compiled, you can run the program with:

  Command : ./application.exe

The repository includes sample .osm files such as:
uic.osm
uiuc.osm
map.osm
These can be used for testing and demonstration purposes.
