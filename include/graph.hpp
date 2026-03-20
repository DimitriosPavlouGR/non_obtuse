// Include once.
#pragma once

// Dependencies.
#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <stack>

// Represents a graph.
template<typename Type>
class Graph {
    private:
        // Adjacency list of the graph.
        std::unordered_map<Type, std::unordered_set<Type>> adjacency_list;
    public:
        // Graph implementation.
        void addNode(Type const& value) {
            // Checks if the value is new.
            if (this->adjacency_list.find(value) == this->adjacency_list.end()) {
                this->adjacency_list[value] = {};
            } else {
                throw std::runtime_error("Cannot use the same value for different vertices");
            }
        }

        // Adds an edge to the graph.
        void addEdge(Type const& u, Type const& v) {
            // Checks if the nodes exist before adding the edge.
            if (this->adjacency_list.find(u) != this->adjacency_list.end() && this->adjacency_list.find(v) != this->adjacency_list.end()) {
                this->adjacency_list[u].insert(v);
                this->adjacency_list[v].insert(u);
            } else {
                throw std::runtime_error("Cannot add edge between nodes that do not exist");
            }
        }

        // Prints the graph.
        void printGraph(void) const {
            // Goes through all the nodes.
            for (const auto& [node, neighbors] : this->adjacency_list) {
                std::cout << "Node [" << node << "] : ";
                for (const auto& neighbor : neighbors) {
                    std::cout << neighbor << " ";
                }
                std::cout << "\n";
            }
        }

        // Checks if the graph has a cycle starting from the starting node.
        bool hasCycleDFS(Type const& starting_node, std::unordered_set<Type>& visited, Type const& parent_node) const {
            // Marks the node as visited.
            visited.insert(starting_node);

            // Goes through all the neighbors.
            for (const auto& neighboring_node : this->adjacency_list.at(starting_node)) {
                // Checks if the node is visited.
                if (visited.find(neighboring_node) == visited.end()) {
                    // Checks if the neighbor has a cycle.
                    if (this->hasCycleDFS(neighboring_node, visited, starting_node)) {
                        return true;
                    }
                } else if (neighboring_node != parent_node) {
                    // A cycle was found.
                    return true;
                }
            }

            // A cycle wasn't found thus false shall be returned.
            return false;
        }

        // Checks if the graph has a cycle.
        bool hasCycle(Type const& dummy_node) const {
            // A set tracking the visited nodes.
            std::unordered_set<Type> visited;

            // Goes through all the unvisited nodes.
            for (auto p :this->adjacency_list) {
                // Node of graph.
                Type node = p.first;

                // Checks that the node is not visited.
                if (visited.find(node) == visited.end()) {
                    // Checks if the connected component containing node has a cycle.
                    if (this->hasCycleDFS(node, visited, dummy_node)) {
                        return true;
                    }
                }
            }

            // Returns false since a cycle wasn't found.
            return false;
        }
};