#include "Subject.h"
#include <iostream>
using namespace std;

void Subject::attach(Observer* obs) {
    observers.push_back(obs);
}

void Subject::detach(Observer* obs) {}

void Subject::notifyObservers() {
    for (Observer* obs : observers) {
        obs->update();
    }
}