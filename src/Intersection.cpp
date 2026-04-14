// src/Intersection.cpp

#include "Intersection.h" // We must import our blueprint!
#include <iostream>

// --- CAR LOGIC ---
Car::Car(int identifier) {
    id = identifier;
    wait_time = 0;
}

// --- INTERSECTION LOGIC ---
Intersection::Intersection() {
    reset();
}

void Intersection::reset() {
    north.clear();
    south.clear();
    east.clear();
    west.clear();
    is_ns_green = true;
    next_car_id = 1;
}

int Intersection::step(int action) {
    int reward = 0;

    if (action == 1) {
        is_ns_green = !is_ns_green;
        reward -= 5;
    }

    if (is_ns_green) {
        if (!north.empty()) north.pop_front();
        if (!south.empty()) south.pop_front();
    } else {
        if (!east.empty()) east.pop_front();
        if (!west.empty()) west.pop_front();
    }

    if (is_ns_green) {
        reward += updateRedLane(east);
        reward += updateRedLane(west);
    } else {
        reward += updateRedLane(north);
        reward += updateRedLane(south);
    }

    return reward;
}

int Intersection::updateRedLane(std::deque<Car>& lane) {
    int lane_penalty = 0;
    for (auto& car : lane) {
        car.wait_time += 1;
        lane_penalty -= 1;
    }
    return lane_penalty;
}

void Intersection::render() {
    std::cout << "-----------------------------------\n";
    std::cout << "        [N: " << north.size() << " cars]\n";
    std::cout << "             |\n";
    std::cout << "            (" << (is_ns_green ? "G" : "R") << ")\n";
    std::cout << "[W: " << west.size() << "] -- INTERSECTION -- [E: " << east.size() << "]\n";
    std::cout << "            (" << (is_ns_green ? "G" : "R") << ")\n";
    std::cout << "             |\n";
    std::cout << "        [S: " << south.size() << " cars]\n";
    std::cout << "-----------------------------------\n";
}

void Intersection::spawnRandomTraffic() {
    north.push_back(Car(next_car_id++));
    north.push_back(Car(next_car_id++));
    east.push_back(Car(next_car_id++));
}

int Intersection::discretizeTraffic(int count) {
    if (count == 0) return 0;
    if (count <= 3) return 1;
    return 2; // Heavy traffic
}


std::string Intersection::getState() {
    std::string state = std::to_string(discretizeTraffic(static_cast<int>(north.size()))) + "-" +
                        std::to_string(discretizeTraffic(static_cast<int>(south.size()))) + "-" +
                        std::to_string(discretizeTraffic(static_cast<int>(east.size()))) + "-" +
                        std::to_string(discretizeTraffic(static_cast<int>(west.size()))) + "-" +
                        (is_ns_green ? "1" : "0");
    return state;
}