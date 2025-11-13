#pragma once

#include <set>

// Forward declaration
class Key;

class SensorNode {
public:
    int id;
    std::set<Key*> keyChain; // Keys this node holds (a "block")

    SensorNode(int id);
    bool hasKey(Key* key) const;
};