#pragma once
#include <string>
using namespace std;
class ship {
private:
 string name;
 int fuel;

public:
    ship(string shipname, int startfuel);
    void printstatus(); 

};