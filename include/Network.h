#pragma once

#include <vector>
#include <string>
#include <map>

// Forward declarations to break circular dependencies
class Key;
class SensorNode;

class Network {
public:
    // BIBD Parameters (from Table 1.1)
    int v; // ϑ (points) = numKeys
    int b; // β (blocks) = numNodes
    int r; // ρ (replication) = keyReplication
    int k; // κ (block size) = keyChainSize
    int l; // λ (pair-wise) = keyChainOverlap

    std::vector<SensorNode*> nodes;
    std::vector<Key*> keyPool;

    Network(int v, int b, int r, int k, int l);
    ~Network();

    void loadDesignFromFile(const std::string& filepath);
    int calculateTheoreticalRekeySize(int numEjected);
    std::vector<Key*> findMinimalRekeySet(const std::vector<SensorNode*>& ejectedNodes);

private:
    std::map<int, SensorNode*> nodeMap;
    std::map<int, Key*> keyMap;

    void clearNetwork();
};