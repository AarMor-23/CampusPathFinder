// graph.h <Starter Code>
// Aaryan Mariselvam 
// Project 6, UIC Map
//
// Basic graph class using adjacency matrix representation.  Currently
// limited to a graph with at most 100 vertices.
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

#pragma once

#include <iostream>
#include <stdexcept>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <algorithm>

using namespace std;

template<typename VertexT, typename WeightT>
class graph{ 
 private:
    map<VertexT, map< VertexT, WeightT> > adj_list;
    int edges;
    int Vertices;
 public:

  graph() {
      edges = 0;
      Vertices = 0;
  }

  int NumVertices() const {
  return Vertices;
}

  int NumEdges() const {
  return edges;
}

bool addVertex(VertexT v) {
if(adj_list.find(v) != adj_list.end()) {
  return false;
}
  
adj_list[v] = map<VertexT, WeightT>();
Vertices++;
return true;
}

bool addEdge(VertexT from, VertexT to, WeightT weight) {
  if(adj_list.find(from) == adj_list.end() || adj_list.find(to) == adj_list.end()) {
    return false;
  }
  
  if(adj_list[from].find(to) != adj_list[from].end()) {
    adj_list[from][to] = weight;
    return true;
  }
  
  adj_list[from][to] = weight;
  edges++;
  
  return true;
}

bool getWeight(VertexT from, VertexT to, WeightT& weight) const {
    // Check if both vertices exist in the graph:
    if (adj_list.find(from) == adj_list.end()) {
        return false; // from vertex does not exist
    }
    if (adj_list.at(from).find(to) == adj_list.at(from).end()) {
        return false; // edge from -> to does not exist
    }
    
    weight = adj_list.at(from).at(to);
    
    return true;
}

  set<VertexT> neighbors(VertexT v) const {
    set<VertexT> V;

    auto row = adj_list.find(v);
    if(row == adj_list.end()) {
        return V; 
    }
    for(auto col : row->second) {
        V.insert(col.first); 
    }
    return V;
}


  vector<VertexT> getVertices() const {
    vector<VertexT> vertices;
    for (auto const& [vertex, _] : adj_list) {
        vertices.push_back(vertex);
    }
    return vertices;
}

  void dump(ostream& output) const {
    output << "**Num vertices: " << this->NumVertices() << endl;
output << "**Num edges: " << this->NumEdges() << endl;

output << endl;
output << "**Vertices:" << endl;
for (const auto& vertex : adj_list) {
  output << " " << vertex.first << endl;
}

output << endl;
output << "**Edges:" << endl;
for (const auto& vertex : adj_list) {
  output << vertex.first << ": ";

  for (const auto& edge : vertex.second) {
    output << "(" << vertex.first << "," << edge.first << "," << edge.second << ") ";
  }

  output << endl;
}
output << "**************************************************" << endl;
  }
};
