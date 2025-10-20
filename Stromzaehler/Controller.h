#pragma once

class SerialCOM2;
class CSocket;

class Controller // Client
{
private:
	// Serielle Schnittstelle (simuliert mit Socket)  
	SerialCOM2* com2; 
	
	// für Socket
	string host; 
	int port;
	CSocket *controllerSocket;

	int werte[24] = { 0 };
	int kdNr;			// Kundenummer
	int anzZaehler;		// Anzahl Zaehler

public:
	
	Controller(string host, int port, int kdNr, int anzZaehler);
	~Controller(void);

	int* ablesenZaehler(int nr);
	int berechnePruefziffer(int *werte);
	bool sendeTagesverbraeuche();
};

