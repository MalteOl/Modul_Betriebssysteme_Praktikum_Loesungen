#ifndef EILAUFTRAG_H
#define EILAUFTRAG_H

#include "auftrag.h"
class Eilauftrag : public Auftrag {
public:
    Eilauftrag(int eindeutigeKennung, int kennungAuftraggeber, int inhaltAuftrag);

};

#endif // EILAUFTRAG_H
