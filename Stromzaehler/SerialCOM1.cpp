#include "stdafx.h"
#include "SerialCOM1.h"


/* Konstruktor SerialCOM1 ()
1) erzeugt einen Server-Socket, 
2) bindet ihn an den angegebenen Port und 
3) versetzt ihn in den Horchzustand (listen()).
*/

SerialCOM1::SerialCOM1(int port)
{
  this->port = 5586;
  // WinSock-DLL einbinden
  WSADATA wsa;
  WSAStartup(MAKEWORD(2,0),&wsa);

  // 1) Server-Socket erzeugen
  this->serverSocket = ::socket(AF_INET, SOCK_STREAM, 0); // Scope-Operator! Ruft den Konstruktor socket(SOCKET socket) von der Klasse SerialCOM2 auf. Kann auch gelöscht wwerden.
  if (this->serverSocket <= 0) 
  {
    std::cerr << "Error: Socket\n";
    return;
  }

  // Erzeuge die Socketadresse des Servers
  SOCKADDR_IN myAddr;
  memset( &myAddr, 0, sizeof(SOCKADDR_IN));
  myAddr.sin_family = AF_INET;
  myAddr.sin_addr.s_addr = htonl(INADDR_ANY);
  myAddr.sin_port = htons((short)this->port);

  // 2) Erzeuge die Bindung an die Serveradresse
  // (d.h. an einen bestimmten Port)
  if (bind(serverSocket, (SOCKADDR*)&myAddr, sizeof(SOCKADDR_IN)) == -1) 
  { 
    closesocket(serverSocket);
    std::cerr << "Error: bind\n"; //std::cerr ist nicht gepuffert, und deshalb für Fehlerausgaben geeignet (wenn z.B. das Programm mitten in der Ausgabe hängen bleibt, dass trotzdem so viel wie möglich ausgegeben wird).
    return;
  }
  // 3) Teile dem Socket mit, dass Verbindungswunsch
  // eines Clients entgegengenommen wird
  if (listen(serverSocket, 5) == -1) 
  {
    closesocket(serverSocket);
    std::cerr << "Error: listen\n";
    return;
  }
}

/* Methode accept()
Bearbeite die Verbindungswunsch von Clients
Der Aufruf von accept() blockiert solange,
bis ein Client Verbindung aufnimmt
*/
SerialCOM2* SerialCOM1::open()
{
  SOCKADDR_IN remoteAddr; //Struktur mit den Elementen 1) Adressfamilie (IPv4), 2) Port und 3) IP-Adresse
  int len = sizeof(SOCKADDR_IN);
  SOCKET clientSocket = ::accept(serverSocket, (SOCKADDR*)&remoteAddr, &len); // Verbindung annehmen und Arbeitssocket (clientSocket) erstellen
  if (clientSocket > 0) // wenn -1, dann ERROR -> Rückgabe NULL
  {
    return new SerialCOM2(clientSocket); // Rückgabe ist durch die dynamische Speicherung ein Zeiger. 
  }
  return NULL;
}


/*  Methode close() */
void SerialCOM1::close()
{
  closesocket(serverSocket);
}