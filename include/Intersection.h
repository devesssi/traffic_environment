// include/Intersection.h

// #pragma once stops the compiler from accidentally reading this blueprint twice
#pragma once 

#include <deque>
#include <vector>
#include <string>

// THE CAR STRUCT
struct Car {
    int id;
    int wait_time;

    // We only declare the constructor here, no logic!
    Car(int identifier); 
};

// THE ENVIRONMENT CLASS
class Intersection {
private:
    std::deque<Car> north;
    std::deque<Car> south;
    std::deque<Car> east;
    std::deque<Car> west;
    

    bool is_ns_green; 
    int next_car_id;

    // Helper function signature
    int updateRedLane(std::deque<Car>& lane);

public:
    // We just list the names of the functions we are promising to build
    Intersection();
    void reset();
    int step(int action);
    void render();
    void spawnRandomTraffic();
    std::string getState();
    int discretizeTraffic(int car_count);    
};