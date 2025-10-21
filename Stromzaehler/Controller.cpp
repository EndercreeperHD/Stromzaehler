#include "stdafx.h"
#include "SerialCOM2.h"
#include "Controller.h"
#include "Date.h"

Controller::Controller(string host, int port, int kdNr, int anzZaehler)
{
	// für Serielle
	com2 = new SerialCOM2(3); 
	com2->open();
	
	// für Socket
	this->port = port;
	this->host = host;

	// Beispielwerte
	this->anzZaehler = anzZaehler; 
	this->kdNr = kdNr;
}


Controller::~Controller(void)
{
	com2->close();
}

// 2.1 Aufgabe
int* Controller::ablesenZaehler(int nr){	
	cout << "------------- Controller------------- " << endl; // nicht Bestandteil der Aufgabe

	// Sende eine Anforderung an die Schnittstelle:
	// SOH | "READ" | STX | 1 | ETX
	string auftrag;
	
	// To Do 
	// Sende den Auftrag zum Stromzaehler.
	// Siehe Testprogramm Controller: "Sende Auftrag: _READ_1_"
	auftrag += SOH;
	auftrag += "READ";
	auftrag += STX;
	auftrag += to_string(nr);
	auftrag += ETX;
	com2->write(auftrag);
	
	cout << "Sende Auftrag: " << auftrag << endl; // nicht Bestandteil der Aufgabe
		
	// To Do 
	// Rufe die Nachricht vom Stromzaehler ab und speichere den String in die Variable nachricht
	// Siehe Testprogramm Controller: "Empfange Nachricht vom Stromzaehler  _0;0;0;2;3;4;5;6;4;2;2;1;2;1;1;0;2;1;1;0;1;2;2;0_
	string nachricht = com2->readLine();
	// To Do Ueberpruefe, ob das Steuerzeichen 'STX' gesendet wurde. Geben nullptr zurück, wenn es NICHT gesendet wurd.
	// STX | 0;0;0;2;3;4;5 ... 5;6;2;1;0 | ETX
	if (nachricht[0] != STX) { 
		cout << "kein STX gefunden\n";
		return nullptr;
	}
	// To Do 
	// Entferne die Steuerzeichen STX und ETX und speichere den string in die Variable "daten"
	// Siehe Testprogramm Controller: "Entferne STX und ETX 0;0;0;2;3;4;5;6;4;2;2;1;2;1;1;0;2;1;1;0;1;2;2;0"
	string daten = nachricht;
	daten.erase(daten.size()-1,1);
	daten.erase(0,1);

	// To Do 
	// Ueberpruefe, ob die Fehlermeldung "ERROR" enthalten ist. Geben dann 99 als Fehlercode zurück.
	// Ansonsten wandel denstring daten in ein Integer-Feld um.
	// Siehe Testprogramm Controller: "Wandel den String in ein Feld von Integern um 000234564221211021101220	
	if (daten.find("ERROR") == true) {
		cout << "ERROR gefunden\n";
		int err[] = { 99 };
		return err;
	}

	// To Do Ueberpruefe, ob das Steuerzeichen 'ETX' gesendet wurde. Geben dann nullptr zurück. 
	if (nachricht[nachricht.size()] == ETX) {
		cout << "ETX nicht gefunden\n";
		return nullptr;
	}
	// Ansonsten gebe das Integer-Feld zurück.

	int help = 0;
	int erg[24] = { 0 };
	for (int i = 0; i < 24; i++) {
		erg[i] = stoi(daten.substr(help, daten.find(';', help)));
		help = daten.find(';', help) + 1;
	}

	if (berechnePruefziffer(erg) == daten[daten.size()]) cout << "Pruefziffer richtig\n";
	else
	{
		cout << "Pruefziffer falsch\n";
		//return nullptr;
	}

	// nicht Bestandteil der Aufgabe
	cout << "Empfange Nachricht vom Stromzaehler \t" << nachricht << endl;
	cout << "Entferne STX und ETX \t\t\t" << daten << endl;
	cout << "Wandel den String in ein Feld von Integern um\t\t"; for (int i : erg) cout << i;
	cout << endl << endl;

	return erg;
}

// 2.2 Aufgabe
int Controller::berechnePruefziffer(int *werte){
	int pruefziffer = 0;
	for (int i = 0; i < 24;i++) {
		if (i % 2 == 0) {
			pruefziffer += werte[i] * 2;
		}
		else {
			pruefziffer += werte[i] * 2;
		}
	}
	pruefziffer %= 10;
	return pruefziffer;
}

bool Controller::sendeTagesverbraeuche(){
	
		bool	ergebnis = true;
		
	
	return ergebnis;
}
