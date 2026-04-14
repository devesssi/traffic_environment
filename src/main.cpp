// src/main.cpp
#include <iostream>
#include "Intersection.h"

int main() {
    Intersection env; 

    std::cout << "=== STARTING TRAFFIC SIMULATION ===\n";
    env.spawnRandomTraffic();
    env.render();
    
    // Ask the environment for the compressed state!
    std::cout << "AI SEES STATE: [" << env.getState() << "]\n";

    std::cout << "\n[Agent Action: 1 (Switch Light)]\n";
    int reward = env.step(1);
    env.render();
    
    std::cout << "Reward received: " << reward << "\n";
    std::cout << "NEW AI STATE: [" << env.getState() << "]\n";

    return 0;
}