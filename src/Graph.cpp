#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int /*number*/) {
    // TODO: first node becomes start_; reject duplicates.
    return false;
}

bool Graph::addEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: validate input; store in both directions.
    return false;
}

bool Graph::updateEdge(int a, int b, int cost) {
    if (a == b || cost < 0) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);

    if (nodeA == nullptr || nodeB == nullptr) {
        return false;
    }

    Edge* edgeAB = findEdge(nodeA, b);
    Edge* edgeBA = findEdge(nodeB, a);

    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    if (edgeAB->cost == cost && edgeBA->cost == cost) {
        return true;
    }

    edgeAB->cost = cost;
    edgeBA->cost = cost;

    invalidateDijkstraCache();

    return true;
}

bool Graph::closeEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);

    Edge* edgeAB = findEdge(nodeA, b);
    Edge* edgeBA = findEdge(nodeB, a);

    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    if (edgeAB->closed && edgeBA->closed) {
        return true;
    }

    edgeAB->closed = true;
    edgeBA->closed = true;

    invalidateDijkstraCache();

    return true;
}

bool Graph::openEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);

    Edge* edgeAB = findEdge(nodeA, b);
    Edge* edgeBA = findEdge(nodeB, a);

    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    if (!edgeAB->closed && !edgeBA->closed) {
        return true;
    }

    edgeAB->closed = false;
    edgeBA->closed = false;

    invalidateDijkstraCache();

    return true;
}

bool Graph::removeEdge(int a, int b) {
    if (a == b) {
        return false;
    }

    Node* nodeA = nodes_.find(a);
    Node* nodeB = nodes_.find(b);

    Edge* edgeAB = findEdge(nodeA, b);
    Edge* edgeBA = findEdge(nodeB, a);

    if (edgeAB == nullptr || edgeBA == nullptr) {
        return false;
    }

    nodeA->edges.removeFirstIf([b](const Edge& edge) {
        return edge.target->number == b;
    });

    nodeB->edges.removeFirstIf([a](const Edge& edge) {
        return edge.target->number == a;
    });

    invalidateDijkstraCache();

    return true;
}

bool Graph::hasNode(int number) const {
    return nodes_.find(number) != nullptr;
}

void Graph::printDfsOrder() {
    // TODO: space-separated, one line; open edges only; independent runs.
}

void Graph::printFairMeetingNodes(
    const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/) {
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache() {
    graphVersion_++;
}

void Graph::dfs(Node* /*node*/) {
    // TODO: skip closed edges; reset visited afterwards.
}

Edge* Graph::findEdge(Node* from, int to) const {
    if (from == nullptr) {
        return nullptr;
    }

    auto* current = from->edges.head();

    while (current != nullptr) {
        if (current->value.target->number == to) {
            return &current->value;
        }

        current = current->next;
    }

    return nullptr;
}