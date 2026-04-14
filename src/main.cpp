// src/main.cpp

#include <iostream>
#include "Intersection.h" // Just grab the blueprint!

int main() {
    Intersection env; // C++ handles all the underlying logic automatically

    std::cout << "=== STARTING TRAFFIC SIMULATION ===\n";
    env.spawnRandomTraffic();
    env.render();

    std::cout << "\n[Agent Action: 1 (Switch Light)]\n";
    int reward = env.step(1);
    env.render();
    std::cout << "Reward received: " << reward << "\n";

    return 0;
}