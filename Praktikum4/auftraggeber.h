#ifndef AUFTRAGGEBER_H
#define AUFTRAGGEBER_H

#include "begrenztewarteschlange.hpp"
#include "eilauftrag.h"
#include "normalauftrag.h"
class Auftraggeber {
    int kennungAuftraggeber;
    BegrenzteWarteschlange<Eilauftrag*> queueEilauftrag;
    BegrenzteWarteschlange<Normalauftrag*> queueNormalauftrag;
    
public:
    Auftraggeber(int kennungAuftraggeber);
    void erstelleAuftrag(int inhaltAuftrag);
};



#endif // AUFTRAGGEBER_H
