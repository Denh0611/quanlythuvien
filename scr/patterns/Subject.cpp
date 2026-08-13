#include "patterns/Subject.h"

void Subject::attach(Observer* obs) {
    if (!obs) return;
    for (Observer* o : observers) {
        if (o == obs) return;
    }
    observers.push_back(obs);
}

void Subject::detach(Observer* obs) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {
        if (*it == obs) {
            observers.erase(it);
            break;
        }
    }
}

void Subject::notifyObservers() {
    auto observersCopy = observers;
    for (Observer* obs : observersCopy) {
        if (obs) {
            obs->update();
        }
    }
}