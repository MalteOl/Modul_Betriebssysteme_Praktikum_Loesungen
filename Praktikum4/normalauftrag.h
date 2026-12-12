#ifndef NORMALAUFTRAG_H
#define NORMALAUFTRAG_H

#include "auftrag.h"
class Normalauftrag : public Auftrag {public:
    Normalauftrag(int eindeutigeKennung, int kennungAuftraggeber, int inhaltAuftrag);
    
};

#endif // NORMALAUFTRAG_H
