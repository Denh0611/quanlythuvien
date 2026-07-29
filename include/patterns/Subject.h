#ifndef SUBJECT_H
#define SUBJECT_H
#include "patterns/Observer.h"
#include <vector>

class Subject {
private:
    std::vector<Observer*> observers;
public:
    void attach(Observer* obs);
    void detach(Observer* obs);
    void notifyObservers();
};
#endif