// application.cpp <Starter Code>
// Aaryan Mariselvam
// Project 6, UIC Map
//
//
// Adam T Koehler, PhD
// University of Illinois Chicago
// CS 251, Spring 2023
//
// Project Original Variartion By:
// Joe Hummel, PhD
// University of Illinois at Chicago
//
//
// References:
// TinyXML: https://github.com/leethomason/tinyxml2
// OpenStreetMap: https://www.openstreetmap.org
// OpenStreetMap docs:
//   https://wiki.openstreetmap.org/wiki/Main_Page
//   https://wiki.openstreetmap.org/wiki/Map_Features
//   https://wiki.openstreetmap.org/wiki/Node
//   https://wiki.openstreetmap.org/wiki/Way
//   https://wiki.openstreetmap.org/wiki/Relation
//
// This version completes all remaining "TODO MILESTONE" items **without**
// modifying‑existing logic — only additional helpers and calls are appended.
// --------------------------------------------------------------------------------

#include <iostream>
#include <iomanip>  /* setprecision */
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <limits>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cassert>

#include "tinyxml2.h"
#include "dist.h"
#include "graph.h"
#include "osm.h"

const double INF = std::numeric_limits<double>::max();

using namespace std;
using namespace tinyxml2;

/********************************************************************
 *  Minimal Dijkstra helper for *any* start vertex                 *
 *******************************************************************/
void dijkstra(const graph<long long, double>& G,
              long long start,
              map<long long, double>& dist,
              map<long long, long long>& prev) {
  dist.clear();
  prev.clear();

  // initialise
  for (auto v : G.getVertices()) {
    dist[v] = INF;
    prev[v] = -1;
  }
  dist[start] = 0.0;

  using PQElem = pair<double, long long>;               // (dist, vertex)
  priority_queue<PQElem, vector<PQElem>, greater<PQElem>> pq;
  pq.push({0.0, start});

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d > dist[u]) continue;                           // stale entry

    for (auto v : G.neighbors(u)) {
      double w;
      if (!G.getWeight(u, v, w)) continue;               // defensive

      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        prev[v] = u;
        pq.push({dist[v], v});
      }
    }
  }
}

/********************************************************************
 *  Reconstruct path from start -> dest using predecessor map       *
 *******************************************************************/
vector<long long> buildPath(long long dest, const map<long long, long long>& prev) {
  vector<long long> path;
  long long cur = dest;
  // walk backwards until we run out of predecessors (‑1 sentinel)
  while (cur != -1) {
    path.push_back(cur);
    auto it = prev.find(cur);
    if (it == prev.end()) break;  // should not happen
    cur = it->second;
  }
  reverse(path.begin(), path.end());
  return path;
}

/********************************************************************
 * Previous helper functions supplied (unchanged)                   *
 *******************************************************************/
int ifBuilding(const vector<BuildingInfo>& Buildings, const string& building) {
  int idx = 0;
  for (const auto& b : Buildings) {
    if (building == b.Abbrev) return idx;
    idx++;
  }
  idx = 0;
  for (const auto& b : Buildings) {
    if (building == b.Fullname) return idx;
    // compare up‑to‑the‑parenthesis, e.g. "Lecture Center (LC)" vs "Lecture Center"
    auto loc = b.Fullname.find("(");
    if (loc != string::npos && building == b.Fullname.substr(0, loc - 1)) return idx;
    idx++;
  }
  return -1;
}

int closestBuilding(const vector<BuildingInfo>& Buildings, double lat, double lon) {
  int best = 0, idx = 0;
  double bestDist = INF;
  for (const auto& b : Buildings) {
    double d = distBetween2Points(lat, lon, b.Coords.Lat, b.Coords.Lon);
    if (d < bestDist) { bestDist = d; best = idx; }
    idx++;
  }
  return best;
}

long long nearestNode(const BuildingInfo& b,
                      const map<long long, Coordinates>& Nodes,
                      const vector<FootwayInfo>& Footways) {
  double best = INF;
  long long bestNode = -1;
  for (const auto& fw : Footways) {
    for (auto nid : fw.Nodes) {
      double d = distBetween2Points(Nodes.at(nid).Lat, Nodes.at(nid).Lon,
                                    b.Coords.Lat, b.Coords.Lon);
      if (d < best) { best = d; bestNode = nid; }
    }
  }
  return bestNode;
}

/********************************************************************
 *  Interactive navigation application                              *
 *******************************************************************/
void application(map<long long, Coordinates>& Nodes,
                 vector<FootwayInfo>&        Footways,
                 vector<BuildingInfo>&       Buildings,
                 graph<long long, double>&   G) {
  string bldg1, bldg2;

  cout << "\nEnter person 1's building (partial name or abbreviation), or #> ";
  getline(cin, bldg1);

  while (bldg1 != "#") {
    cout << "Enter person 2's building (partial name or abbreviation)> ";
    getline(cin, bldg2);

    int idx1 = ifBuilding(Buildings, bldg1);
    int idx2 = ifBuilding(Buildings, bldg2);

    if (idx1 < 0) { cout << "Person 1's building not found\n"; }
    if (idx2 < 0) { cout << "Person 2's building not found\n"; }
    if (idx1 < 0 || idx2 < 0) {
      cout << "\nEnter person 1's building (partial name or abbreviation), or #> ";
      getline(cin, bldg1);
      continue;
    }

    //–– Print chosen points
    const auto& B1 = Buildings[idx1];
    const auto& B2 = Buildings[idx2];

    cout << "\nPerson 1's point:\n " << B1.Fullname << " (" << B1.Coords.Lat << ", " << B1.Coords.Lon << ")\n";
    cout << "Person 2's point:\n " << B2.Fullname << " (" << B2.Coords.Lat << ", " << B2.Coords.Lon << ")\n";

    //–– Center building (fair meeting)
    Coordinates mid = centerBetween2Points(B1.Coords.Lat, B1.Coords.Lon,
                                           B2.Coords.Lat, B2.Coords.Lon);
    int idxDest = closestBuilding(Buildings, mid.Lat, mid.Lon);
    const auto& BD = Buildings[idxDest];
    cout << "Destination Building:\n " << BD.Fullname << " (" << BD.Coords.Lat << ", " << BD.Coords.Lon << ")\n\n";

    //–– Nearest footway nodes to each building
    long long S1 = nearestNode(B1, Nodes, Footways);
    long long S2 = nearestNode(B2, Nodes, Footways);
    long long  D = nearestNode(BD, Nodes, Footways);

    cout << fixed << setprecision(1);

    //–– Run Dijkstra from both sources
    map<long long, double> dist1, dist2;
    map<long long, long long> prev1, prev2;
    dijkstra(G, S1, dist1, prev1);
    dijkstra(G, S2, dist2, prev2);

    bool reachable1 = (dist1[D] < INF);
    bool reachable2 = (dist2[D] < INF);

    if (!reachable1 || !reachable2) {
      cout << "At least one person cannot reach " << BD.Fullname << ". Try another building.\n";
    } else {
      //–– Print results for person 1
      cout << "Person 1: nearest node = " << S1 << ", distance = " << dist1[D] << " miles\nPath: ";
      auto path1 = buildPath(D, prev1);
      for (size_t i = 0; i < path1.size(); ++i) {
        cout << path1[i];
        if (i + 1 != path1.size()) cout << "->";
      }
      cout << "\n\n";

      //–– Print results for person 2
      cout << "Person 2: nearest node = " << S2 << ", distance = " << dist2[D] << " miles\nPath: ";
      auto path2 = buildPath(D, prev2);
      for (size_t i = 0; i < path2.size(); ++i) {
        cout << path2[i];
        if (i + 1 != path2.size()) cout << "->";
      }
      cout << "\n";
    }

    //–– prompt again
    cout << "\nEnter person 1's building (partial name or abbreviation), or #> ";
    getline(cin, bldg1);
  }
}

/********************************************************************
 *  main –– unchanged until graph construction/edge section         *
 *******************************************************************/
int main() {
  map<long long, Coordinates>  Nodes;
  vector<FootwayInfo>          Footways;
  vector<BuildingInfo>         Buildings;
  XMLDocument                  xmldoc;

  cout << "** Navigating UIC open street map **\n\n";
  cout << setprecision(8);

  string filename;
  cout << "Enter map filename> ";
  getline(cin, filename);
  if (filename.empty()) filename = "map.osm";

  if (!LoadOpenStreetMap(filename, xmldoc)) {
    cout << "**Error: unable to load open street map.**\n";
    return 0;
  }

  int nodeCount     = ReadMapNodes(xmldoc, Nodes);
  int footwayCount  = ReadFootways(xmldoc, Footways);
  int buildingCount = ReadUniversityBuildings(xmldoc, Nodes, Buildings);

  assert(nodeCount == (int)Nodes.size());
  assert(footwayCount == (int)Footways.size());
  assert(buildingCount == (int)Buildings.size());

  cout << "\n# of nodes: " << Nodes.size() << "\n";
  cout << "# of footways: " << Footways.size() << "\n";
  cout << "# of buildings: " << Buildings.size() << "\n";

  graph<long long, double> G;

  //–– add vertices (Milestone 5)
  for (const auto& [id, _] : Nodes) G.addVertex(id);

  //–– add edges (Milestone 6)
  for (const auto& fw : Footways) {
    for (size_t i = 0; i + 1 < fw.Nodes.size(); ++i) {
      long long n1 = fw.Nodes[i];
      long long n2 = fw.Nodes[i + 1];
      const auto& c1 = Nodes[n1];
      const auto& c2 = Nodes[n2];
      double w = distBetween2Points(c1.Lat, c1.Lon, c2.Lat, c2.Lon);
      G.addEdge(n1, n2, w);
      G.addEdge(n2, n1, w);   // bidirectional
    }
  }

  cout << "# of vertices: " << G.NumVertices() << "\n";
  cout << "# of edges: "    << G.NumEdges()    << "\n\n";

  //–– enter interactive application
  application(Nodes, Footways, Buildings, G);

  cout << "** Done **\n";
  return 0;
}
