#pragma once

#include <set>

// Forward declaration
class SensorNode;

class Key {
public:
    int id;
    std::set<SensorNode*> holders; // Nodes that hold this key

    Key(int id);
};

