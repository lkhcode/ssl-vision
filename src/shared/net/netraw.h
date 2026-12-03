#ifndef _INCLUDED_NETRAW_H_
#define _INCLUDED_NETRAW_H_

#include <cstdint>
#ifdef _WIN32
#include <winsock2.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif

#include <stdio.h>
#include <string.h>

namespace Net{

#ifdef _WIN32
using Socket = SOCKET;
using AddressLength = int;
constexpr Socket InvalidSocket = INVALID_SOCKET;
#else
using Socket = int;
using AddressLength = socklen_t;
constexpr Socket InvalidSocket = -1;
#endif

//====================================================================//
//  Net::Address: Network address class
//  (C) James Bruce
//====================================================================//

class Address{
  sockaddr addr;
  AddressLength addr_len;
public:
  Address()
    {memset(&addr,0,sizeof(addr)); addr_len=0;}
  Address(const Address &src)
    {copy(src);}
  ~Address()
    {reset();}

  bool setHost(const char *hostname,int port);
  void setAny(int port=0);

  bool operator==(const Address &a) const
    {return(addr_len==a.addr_len && memcmp(&addr,&a.addr,addr_len)==0);}
  void copy(const Address &src)
    {memcpy(&addr,&src.addr,src.addr_len); addr_len=src.addr_len;}
  void reset()
    {memset(&addr,0,sizeof(addr)); addr_len=0;}
  void clear()
    {reset();}

  std::uint32_t getInAddr() const;

  void print(FILE *out = stdout) const;

  friend class UDP;
};

//====================================================================//
//  Net::UDP: Simple raw UDP messaging
//  (C) James Bruce
//====================================================================//

class UDP {
  Socket fd = InvalidSocket;
public:
  unsigned sent_packets;
  unsigned sent_bytes;
  unsigned recv_packets;
  unsigned recv_bytes;
public:
  UDP() {close();}
  ~UDP() {close();}
  UDP(const UDP &) = delete;
  UDP &operator=(const UDP &) = delete;

  bool open(int port = 0, bool share_port_for_multicasting=false, bool multicast_include_localhost=false, bool blocking=false);
  bool addMulticast(const Address &multiaddr,const Address &localInterface);
  void close();
  bool isOpen() const
    {return(fd != InvalidSocket);}

  bool send(const void *data,int length,const Address &dest);
  int  recv(void *data,int length,Address &src);
  bool wait(int timeout_ms = -1) const;
  bool havePendingData() const
    {return(wait(0));}

  Socket getFd() const
    {return(fd);}
};

}; // namespace Net

#endif
