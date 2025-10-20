#pragma comment(lib,"ws2_32.lib")

// Steuerzeichen
#define SOH 0x01
#define STX 0x02
#define ETX 0x03
#define EOT 0x04
#define ACK 0x06
#define NAK 0x15


class SerialCOM2
{
private:

  std::string	host;
  int			port;
  SOCKET		socket;

  	bool rts;
	bool dts;
	bool cts;
	bool dsr;


public:

				SerialCOM2			(int port);
				SerialCOM2			(SOCKET socket);  // wird zur Socketerzeugung beim SerialCOM1 benoetigt
  bool			open			(void); //statt open	
  int			dataAvailable	(void);
  void			write			(int b);
  void			write			(char* b, int len);
  void			write			(std::string s);
  int			read			(void);
  int			read			(char* b, int len);
  std::string	readLine		(void);
  void			close			(void);


  void setRTS(bool arg);
  void setDTR(bool arg);
  bool isCTS(); 
  bool isDSR(); 

};