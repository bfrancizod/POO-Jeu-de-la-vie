#include "RegleConway.h"

bool RegleConway::calculer(bool vivant, int nbVoisines) const
{
    if (vivant) {
        // Une cellule vivante survit avec deux ou trois voisines, sinon elle meurt.
        return nbVoisines == 2 || nbVoisines == 3;
    }
    // Une cellule morte naît avec exactement trois voisines.
    return nbVoisines == 3;
}
