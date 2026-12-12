#include "auftraggeber.h"

void Auftraggeber::erstelleAuftrag(int inhaltAuftrag)
{
    Eilauftrag* eilAuftrag = new Eilauftrag(1,kennungAuftraggeber,inhaltAuftrag);
    queueEilauftrag.hinzufügen(eilAuftrag);
}

Auftraggeber::Auftraggeber(int kennungAuftraggeber) : kennungAuftraggeber(kennungAuftraggeber)
{

}
