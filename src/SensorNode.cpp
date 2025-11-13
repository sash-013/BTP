#include "SensorNode.h"
#include "Key.h" // Include the full definition

SensorNode::SensorNode(int id) : id(id) {}

bool SensorNode::hasKey(Key* key) const {
    return keyChain.count(key);
}