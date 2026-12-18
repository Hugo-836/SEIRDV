#pragma once
#include "Etat.h"
#include "Parametres.h"

class Modele{
private:
    Parametres p;

public:
    void initialiser(const Parametres& p_);
    Etat derivee(const Etat& e) const;
};