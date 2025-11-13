#include "Network.h"
#include "Key.h"        // <-- ADDED (Fix for Error 1)
#include "SensorNode.h" // <-- ADDED (Fix for Error 1)
#include <fstream>
#include <sstream>
#include <iostream>
#include <set>
#include <cmath>        // <-- ADDED (Fix for Error 2)
#include <algorithm>

Network::Network(int v, int b, int r, int k, int l)
    : v(v), b(b), r(r), k(k), l(l) {}

Network::~Network() {
    clearNetwork();
}

void Network::clearNetwork() {
    for (SensorNode* node : nodes) delete node;
    for (Key* key : keyPool) delete key;
    nodes.clear();
    keyPool.clear();
    nodeMap.clear();
    keyMap.clear();
}

void Network::loadDesignFromFile(const std::string& filepath) {
    clearNetwork();

    std::cout << "Loading design from " << filepath << "..." << std::endl;
    std::cout << "Parameters: (v=" << v << ", b=" << b << ", r=" << r << ", k=" << k << ", l=" << l << ")" << std::endl;

    // 1. Create all Keys (v)
    for (int i = 0; i < v; ++i) {
        Key* newKey = new Key(i);
        keyPool.push_back(newKey);
        keyMap[i] = newKey;
    }

    // 2. Create all Nodes (b) and read the design
    std::ifstream file(filepath);
    std::string line;
    int nodeId = 0;

    while (std::getline(file, line) && nodeId < b) {
        if (line.empty() || line[0] == '#') continue;

        SensorNode* newNode = new SensorNode(nodeId);
        nodes.push_back(newNode);
        nodeMap[nodeId] = newNode;

        std::stringstream ss(line);
        int keyId;
        while (ss >> keyId) {
            if (keyMap.count(keyId)) {
                Key* key = keyMap[keyId];
                newNode->keyChain.insert(key); // Node holds key
                key->holders.insert(newNode);  // Key is held by node
            }
        }
        nodeId++;
    }
    std::cout << "Loaded " << nodes.size() << " nodes and " << keyPool.size() << " keys." << std::endl;
}

/**
 * This is the direct implementation of the formulas from Chapter 3.
 * --- CORRECTED LOGIC ---
 */
int Network::calculateTheoreticalRekeySize(int n) {
    if (n <= 0) return 0;

    // Helper for combinations C(n, k)
    auto combinations = [](int n, int k) -> long {
        if (k < 0 || k > n) return 0;
        if (k == 0 || k == n) return 1;
        if (k > n / 2) k = n - k;
        long res = 1;
        for (int i = 1; i <= k; ++i) {
            res = res * (n - i + 1) / i;
        }
        return res;
    };

    long k_choose_2 = combinations(this->k, 2);

    if (this->k == 2) {
        // Based on Theorem 3.11 and 3.13 [cite: 1623-1624, 1654-1655]
        // Ω = ⌈(ϑ-n)/κ⌉
        return static_cast<int>(std::ceil((double)(this->v - n) / this->k));
    } 
    // --- START CORRECTION (Error 3) ---
    else if (this->k >= 3) {
        if (n == 1) {
            // Based on Theorem 3.6 (n=1) 
            // Ω = ⌈(ϑ - 1 + C(κ, 2)) / κ⌉
            return static_cast<int>(std::ceil((double)(this->v - 1 + k_choose_2) / this->k));
        } else {
            // Based on Corollary 3.16 (for n > 1) 
            // Ω = ⌊(ϑ - n + C(κ, 2)) / κ⌋
            return static_cast<int>(std::floor((double)(this->v - n + k_choose_2) / this->k));
        }
    }
    // --- END CORRECTION ---

    return -1; // Should not be reached
}


/**
 * This is the greedy algorithm to *find* the actual re-keying set.
 */
std::vector<Key*> Network::findMinimalRekeySet(const std::vector<SensorNode*>& ejectedNodes) {
    std::vector<Key*> rekeySolution;
    
    // 1. Identify all remaining nodes
    std::set<SensorNode*> remainingNodes(nodes.begin(), nodes.end());
    std::set<Key*> availableKeys(keyPool.begin(), keyPool.end());

    for (SensorNode* ejected : ejectedNodes) {
        remainingNodes.erase(ejected);
        // Remove keys held by ejected nodes from the available pool
        for (Key* k : ejected->keyChain) {
            availableKeys.erase(k);
        }
    }

    // 2. Identify nodes that need to be "covered"
    std::set<SensorNode*> uncoveredNodes = remainingNodes;

    // 3. Run greedy Set Cover algorithm
    while (!uncoveredNodes.empty()) {
        Key* bestKey = nullptr;
        int maxCover = 0;

        // Find the key in availableKeys that covers the most uncoveredNodes
        for (Key* key : availableKeys) {
            int currentCover = 0;
            for (SensorNode* node : uncoveredNodes) {
                if (node->hasKey(key)) {
                    currentCover++;
                }
            }

            if (currentCover > maxCover) {
                maxCover = currentCover;
                bestKey = key;
            }
        }

        if (bestKey == nullptr) {
            break;
        }

        // 4. Add the best key to our solution
        rekeySolution.push_back(bestKey);
        availableKeys.erase(bestKey); 

        // 5. Remove the newly covered nodes from the uncovered set
        std::set<SensorNode*> nodesToCover = uncoveredNodes; 
        for (SensorNode* node : nodesToCover) {
            if (node->hasKey(bestKey)) {
                uncoveredNodes.erase(node);
            }
        }
    }

    return rekeySolution;
}