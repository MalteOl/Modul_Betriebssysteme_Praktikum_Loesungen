#ifndef BEGRENZTEWARTESCHLANGE_H
#define BEGRENZTEWARTESCHLANGE_H

#include <queue>
template<typename T>
class BegrenzteWarteschlange {
    std::queue<T> innereWarteschlange;
    int kapazität = 5;
    
public:
    bool hinzufügen(T neuesElement) {
        if(innereWarteschlange.size() < kapazität + 1) {
            innereWarteschlange.push(neuesElement);
            return true;
        }
        else { return false; }
    }

    int size()
    {
        return innereWarteschlange.size();
    }
};

#endif // BEGRENZTEWARTESCHLANGE_H
