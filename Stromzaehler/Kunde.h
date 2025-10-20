#pragma once
#include "stdafx.h"

// 2.5 Aufgabe
class Kunde
{
private:
	static int autonr;
	int kdNr;
	string name;
	int verbrauchAktuellerMonat[31][24];
	int verbrauchVormonat[31];

public:
	void eintragenVerbauch(int tag, int *werte){}
	int getKdNr(){return kdNr;}

	Kunde(string n)
	{
		kdNr = ++autonr;
		name = n;
	}

	~Kunde(void)
	{
	}
};


