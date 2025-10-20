#pragma once

#include "SerialCOM2.h"
// #include <Windows.h> in die stdafx.h
// ;_CRT_SECURE_NO_WARNINGS Eigenschaften >> C++ >> Präprozessor



class SerialCOM1
{
private:
	int			port;
	SOCKET		serverSocket;


public:
	SerialCOM1	(int port);
	SerialCOM2* open(void);
	void		close (void);



};