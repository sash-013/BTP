#include "Network.h"
#include "Key.h"        // <-- ADDED
#include "SensorNode.h" // <-- ADDED
#include <iostream>
#include <vector>

void printKeySet(const std::string& title, const std::vector<Key*>& keySet) {
    std::cout << title << " (Size: " << keySet.size() << "): { ";
    for (Key* k : keySet) {
        std::cout << "K" << k->id << " ";
    }
    std::cout << "}" << std::endl;
}

int main() {
    // These parameters are for the (9, 12, 4, 3, 1)-BIBD in Example 3.2
    // v=9 keys, b=12 nodes, r=4 nodes/key, k=3 keys/node, l=1
    Network net(9, 12, 4, 3, 1);
    net.loadDesignFromFile("designs/example3.2.txt");

    std::cout << "\n--- Simulation 1: Single Node Ejection (n=1) ---" << std::endl;
    
    // Test based on Chapter 3, Section 3.2
    // We are using k=3, so Theorem 3.6 applies.
    int n1 = 1;
    int theoreticalOmega1 = net.calculateTheoreticalRekeySize(n1);
    std::cout << "[Chapter 3 Theory] Theorem 3.6 (k=3, n=1): Expected Ω = " << theoreticalOmega1 << std::endl;

    // Eject Node 0 (which holds keys {0, 1, 2})
    std::vector<SensorNode*> ejected_n1 = {net.nodes[0]};
    std::vector<Key*> actualRekeySet1 = net.findMinimalRekeySet(ejected_n1);
    printKeySet("[Simulation] Actual re-key set", actualRekeySet1);

    if ((int)actualRekeySet1.size() == theoreticalOmega1) {
        std::cout << "SUCCESS: Simulation size matches theoretical size." << std::endl;
    } else {
        std::cout << "FAILURE: Simulation size does not match theory." << std::endl;
    }

    std::cout << "\n--- Simulation 2: Simultaneous Ejection (n=2) ---" << std::endl;

    // Test based on Chapter 3, Section 3.3
    // We are using k=3, so Corollary 3.16 applies.
    int n2 = 2;
    int theoreticalOmega2 = net.calculateTheoreticalRekeySize(n2);
    std::cout << "[Chapter 3 Theory] Corollary 3.16 (k=3, n=2): Expected Ω = " << theoreticalOmega2 << std::endl;

    // Eject Node 0 (Keys {0,1,2}) and Node 1 (Keys {3,4,5})
    std::vector<SensorNode*> ejected_n2 = {net.nodes[0], net.nodes[1]};
    std::vector<Key*> actualRekeySet2 = net.findMinimalRekeySet(ejected_n2);
    printKeySet("[Simulation] Actual re-key set", actualRekeySet2);

    if ((int)actualRekeySet2.size() == theoreticalOmega2) {
        std::cout << "SUCCESS: Simulation size matches theoretical size." << std::endl;
    } else {
        std::cout << "FAILURE: Simulation size does not match theory." << std::endl;
    }

    return 0;
}
