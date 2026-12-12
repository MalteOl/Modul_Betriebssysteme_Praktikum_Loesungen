#include "auftraggeber.h"
#include <random>

using namespace std;


int main()
{
    // TODO: Pointer, der zu Eilauftrag oder Normalauftrag verweist
    Auftraggeber auftraggeber(100);
    // random so, dass Zufall immer greift und nicht nur 1x
    std::random_device rd;
    int inhaltAuftrag = rd() % 1001;
    auftraggeber.erstelleAuftrag(inhaltAuftrag);
    //auftraggeber.erstelleEilauftrag(x);
    //auftraggeber.erstelleNormalauftrag(x);

    return 0;
}








