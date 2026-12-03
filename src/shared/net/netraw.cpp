#include "netraw.h"

#ifdef _WIN32
#include <ws2tcpip.h>
#else
#include <netdb.h>
#include <poll.h>
#include <unistd.h>
#include <fcntl.h>
#endif

namespace Net{

#ifdef _WIN32
namespace {
struct Winsock {
  WSADATA data{};
  const int status = WSAStartup(MAKEWORD(2, 2), &data);
  ~Winsock() {
    if (status == 0) WSACleanup();
  }
};

bool winsockReady() {
  static const Winsock winsock;
  return winsock.status == 0;
}
}  // namespace
#endif

//====================================================================//
//  Net::Address: Network address class
//  (C) James Bruce
//====================================================================//

bool Address::setHost(const char *hostname,int port)
{
#ifdef _WIN32
  if (!winsockReady()) return false;
#endif
  addrinfo hints{};
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_DGRAM;
  addrinfo *res = nullptr;
  if (getaddrinfo(hostname, nullptr, &hints, &res) != 0) return false;

  sockaddr_in sockname = *reinterpret_cast<const sockaddr_in *>(res->ai_addr);
  freeaddrinfo(res);
  sockname.sin_port = htons(port);
  addr_len = sizeof(sockname);
  memcpy(&addr, &sockname, addr_len);
  return true;
}

void Address::setAny(int port)
{
  sockaddr_in sockname{};
  sockname.sin_family = AF_INET;
  sockname.sin_addr.s_addr = htonl(INADDR_ANY);
  sockname.sin_port = htons(port);
  addr_len = sizeof(sockname);
  memcpy(&addr, &sockname, addr_len);
}

std::uint32_t Address::getInAddr() const
{
  const sockaddr_in *s = (sockaddr_in*)(&addr);
  return(s->sin_addr.s_addr);
}

void Address::print(FILE *out) const
{
  if(!addr_len){
    printf("null");
    return;
  }

  sockaddr_in *sockname = (sockaddr_in*)(&addr);
  if(sockname->sin_family == AF_INET){
    unsigned a = ntohl(sockname->sin_addr.s_addr);
    unsigned short p = ntohs(sockname->sin_port);

    fprintf(out,"%d.%d.%d.%d:%d",
            (a>>24)&0xFF, (a>>16)&0xFF, (a>>8)&0xFF, a&0xFF, p);
  }else{
    fprintf(out,"?");
  }
}

//====================================================================//
//  Net::UDP: Simple raw UDP messaging
//  (C) James Bruce
//====================================================================//

bool UDP::open(int port, bool share_port_for_multicasting, bool multicast_include_localhost, bool blocking)
{
  close();
#ifdef _WIN32
  if (!winsockReady()) return false;
#endif
  fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (!isOpen()) return false;

  if (!blocking) {
#ifdef _WIN32
    u_long nonblocking = 1;
    const bool configured = ioctlsocket(fd, FIONBIO, &nonblocking) == 0;
#else
    const int flags = fcntl(fd, F_GETFL, 0);
    const bool configured = flags >= 0 && fcntl(fd, F_SETFL, flags | O_NONBLOCK) == 0;
#endif
    if (!configured) {
      close();
      return false;
    }
  }

  if (share_port_for_multicasting) {
    int reuse=1;
    if(setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse,sizeof(reuse))!=0) {
      fprintf(stderr,"ERROR WHEN SETTING SO_REUSEADDR ON UDP SOCKET\n");
      fflush(stderr);
    }
    /*if(setsockopt(fd, SOL_SOCKET, SO_REUSEPORT, 1)!=0) {
      fprintf(stderr,"ERROR WHEN SETTING SO_REUSEPORT ON UDP SOCKET\n");
      fflush(stderr);
    }*/
  }

  if (multicast_include_localhost) {
    int yes = 1;
    // allow packets to be received on this host
    if (setsockopt(fd, IPPROTO_IP, IP_MULTICAST_LOOP, (const char*)&yes, sizeof(yes))!=0) {
        fprintf(stderr,"ERROR WHEN SETTING IP_MULTICAST_LOOP ON UDP SOCKET\n");
        fflush(stderr);
    }
  }
  const int ttl = 32;
  int ret = setsockopt(fd, IPPROTO_IP, IP_MULTICAST_TTL,
                       reinterpret_cast<const char *>(&ttl), sizeof(ttl));
  if(ret != 0)
  {
    printf("ERROR %d WHEN SETTING IP_MULTICAST_TTL\n", ret);
    close();
    return false;
  }

  // bind socket to port if nonzero
  if(port != 0){
    Address bindAddress;
    bindAddress.setAny(port);
    if (bind(fd, &bindAddress.addr, bindAddress.addr_len) != 0) {
      close();
      return false;
    }
  }



  /*
  // allow port reuse (for when a program is quickly restarted)
  // (not sure we really need this)
  int one = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
  */

  return(true);
}

bool UDP::addMulticast(const Address &multiaddr,const Address &localInterface)
{
  static const bool debug = false;
  struct ip_mreq imreq;
  imreq.imr_multiaddr.s_addr = multiaddr.getInAddr();
  imreq.imr_interface.s_addr = localInterface.getInAddr();

  if(debug){
    printf("0x%08X 0x%08X\n",
           (unsigned)localInterface.getInAddr(),
           (unsigned)INADDR_ANY);
  }

  int ret = setsockopt(fd, IPPROTO_IP, IP_ADD_MEMBERSHIP,
                       reinterpret_cast<const char *>(&imreq), sizeof(imreq));
  if(debug) printf("ret=%d\n",ret);
  if(ret != 0)
    return false;
    
  //set multicast output interface
  ret = setsockopt(fd, IPPROTO_IP, IP_MULTICAST_IF,
                   reinterpret_cast<const char *>(&imreq.imr_interface),
                   sizeof(imreq.imr_interface));
  if(debug) printf("ret=%d\n",ret);

  return(ret == 0);
}

void UDP::close()
{
  if (isOpen()) {
#ifdef _WIN32
    closesocket(fd);
#else
    ::close(fd);
#endif
  }
  fd = InvalidSocket;

  sent_packets = 0;
  sent_bytes   = 0;
  recv_packets = 0;
  recv_bytes   = 0;
}

bool UDP::send(const void *data,int length,const Address &dest)
{
  int len = sendto(fd,static_cast<const char *>(data),length,0,&dest.addr,dest.addr_len);

  if(len > 0){
    sent_packets++;
    sent_bytes += len;
  }

  return(len == length);
}

int UDP::recv(void *data,int length,Address &src)
{
  src.addr_len = sizeof(src.addr);
  int len = recvfrom(fd,static_cast<char *>(data),length,0,&src.addr,&src.addr_len);

  if(len > 0){
    recv_packets++;
    recv_bytes += len;
  }

  return(len);
}

bool UDP::wait(int timeout_ms) const
{
  if (!isOpen()) return false;
  pollfd pfd{fd, POLLIN, 0};
#ifdef _WIN32
  const int ready = WSAPoll(&pfd, 1, timeout_ms);
#else
  const int ready = poll(&pfd, 1, timeout_ms);
#endif
  return ready > 0 && (pfd.revents & POLLIN) != 0;
}

}; // namespace Net

//====================================================================//
//  Testing Code
//====================================================================//
// compile with: g++ -g -Wall -O2 -DNETRAW_TEST netraw.cc -o nettest

#ifdef NETRAW_TEST

static const int Size = 32;

const char *hostname = "localhost";
int port = 2000;

void EchoServer()
{
  Net::UDP net;
  Net::Address addr;

  char msg[Size+1];
  net.open(port);

  while(true){
    if(net.wait()){
      int l = net.recv(msg,Size,addr);
      if(l > 0){
        msg[l] = 0;

        printf("["); addr.print();
        printf("]: %s",msg);
        if(msg[l-1] != '\n') printf("\n");

        net.send(msg,l,addr);
      }
    }
  }

  net.close();
}

void EchoClient()
{
  Net::UDP net;
  Net::Address addr,raddr;
  char msg[Size+1];
  int l;

  addr.setHost(hostname,port);
  net.open();

  while(fgets(msg,Size,stdin)){
    l = strlen(msg);
    net.send(msg,l,addr);

    net.wait(1000);
    l = net.recv(msg,Size,raddr);

    msg[l] = 0;
    printf("reply: %s",msg);
  }
}

int main(int argc, char **argv)
{
  char ch;
  bool server = false;
  bool client = false;

  while((ch = getopt(argc, argv, "sc:p:")) != EOF){
    switch(ch){
      case 's': server = true; break;
      case 'c': client = true; hostname = optarg; break;
      case 'p': port = atoi(optarg); break;
    }
  }

  if(server == client) exit(1);

  if(server){
    EchoServer();
  }else{
    EchoClient();
  }
}
#endif
