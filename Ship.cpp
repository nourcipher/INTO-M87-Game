#include "ship.h"
#include <iostream>
using namespace std;
ship ::ship(string shipname, int startfuel)
     :name(shipname), fuel(startfuel) {

}
void ship::printstatus() {
    cout << name << "| fuel:" << fuel << endl;
    
}



