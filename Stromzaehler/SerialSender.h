#pragma once
#include "stdafx.h"
#include "SerialCOM1.h"


class SerialSender 
{
private:
	// Anders als bei der Seriellen, sonnst alles gleich
	SerialCOM1 *com2; // Serversocket
	SerialCOM2 *com1; // Arbeitssocket

	string text;

public:

	SerialSender(void)
	{
		// Anders als bei der Seriellen, sonnst alles gleich
		com2 = new SerialCOM1(3);
		com1 = com2->open(); 
	}

	void empfangenUndSende() {
		while (true) {
			cout << "------------- Stromzaehler -------------" << endl; 
		 	string daten = com1->readLine();
			cout << "Empfange den Auftrag: " << daten << endl;
			if (daten[0] != SOH)
			{
				cout << "Kein SOH gefunden! - Abbruch " << daten[0] << endl; return;
			}
			//cout << "Vorzeichen empfangen " << daten[0] << endl;

			string nachricht = "";
			int i = 1;
			for (; daten[i] != STX; i++) {
				nachricht += daten[i];
			}

			if (nachricht == "READ")
			{
				// cout << "READ empfangen" << endl;
			}
			else {
				cout << "Kein READ empfangen! - Abbruch." << endl;
				return;
			}

			//cout << "Zaehler " << daten[i + 1] << " wurde angefragt." << endl;
			if (daten[i + 2] != ETX) return;
			//Simulation der Antwort vom Stromzaehler
			string 	antwort;
			antwort = STX;
			if (daten[i + 1] == '1') {
				antwort += "0;0;0;2;3;4;5;6;4;2;2;1;2;1;1;0;2;1;1;0;1;2;2;0";
			}
			else if (daten[i + 1] == '2') {
				antwort += "9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9;9";
			}
			else {
				antwort += "ERROR";
			}
			antwort += ETX;
			com1->write(antwort);
			
			cout << "Sende die Tagesverbaeuche: " << antwort << endl; 
		}
	
	}



	~SerialSender(void)
	{
//		com1->close();
	}
};

