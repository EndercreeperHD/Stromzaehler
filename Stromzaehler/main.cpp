
// Stromzaehler.cpp : Definiert den Einstiegspunkt für die Konsolenanwendung.
//

#include "stdafx.h"
#include "Controller.h"
#include "SerialSender.h"

#include "Kunde.h"
#include "Server.h"

int  Kunde::autonr = 0;
void stromzaehler();
void controller();


int main()
{
	Kunde k1("Anton");
	Kunde k2("Betty");

	int typ;
	cout<< endl << "[1] Stromzaehler"
		<< endl << "[2] Controller"
		<< endl << "Bitte auswaehlen --> ";

	cin >> typ;
	cout << endl;
	
	if (typ == 1) stromzaehler();	// fungiert als Stromzaehler (Klasse Server und ServerSocket)
	if (typ == 2) controller();		// fungiert als Controller (Klasse Client)
	
	system("pause"); // Nur für die X-Modem.exe notwendig, damit das Konsolenfenster bleibt.
	return 0;
}

void stromzaehler() {
	Server sSocket;

	SerialSender sCom;

	sCom.empfangenUndSende();
	//sSocket.empfangeVomController();
}

void controller(){
	Controller c1("127.0.0.1", 4321, 4711, 2);
	c1.ablesenZaehler(2);
	system("pause"); // Nur für die X-Modem.exe notwendig, damit das Konsolenfenster geöffnet bleibt.
}

