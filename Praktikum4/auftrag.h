#ifndef AUFTRAG_H
#define AUFTRAG_H

class Auftrag {
    int auftragKennung; // TODO: Nummerierung darf sich nicht wiederholen
    int kennungAuftraggeber;
    int inhaltAuftrag;  // TODO: darf zufällige Zahl zwischen 0 und 1000 sein
public:
    Auftrag(int eindeutigeKennung, int kennungAuftraggeber, int inhaltAuftrag);
    
};



#endif // AUFTRAG_H
