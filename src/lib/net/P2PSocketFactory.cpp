/*
 * Deskflow / Synergy -- mouse and keyboard sharing utility
 */

#include "net/P2PSocketFactory.h"
#include "net/TCPSocket.h"
#include "net/TCPListenSocket.h"

P2PSocketFactory::P2PSocketFactory(IEventQueue *events, SocketMultiplexer *socketMultiplexer, uint16_t port) :
    m_events(events),
    m_socketMultiplexer(socketMultiplexer),
    m_port(port)
{
  LanMouseConfigFFI cfg;
  cfg.port = m_port;
  cfg.bidirectional = true;
  lanmouse_ffi_init(&cfg);
}

P2PSocketFactory::~P2PSocketFactory()
{
  lanmouse_ffi_stop();
}

IDataSocket *P2PSocketFactory::create(bool secure, IArchNetwork::EAddressFamily family) const
{
  return new TCPSocket(m_events, m_socketMultiplexer, family);
}

IListenSocket *P2PSocketFactory::createListen(bool secure, IArchNetwork::EAddressFamily family) const
{
  return new TCPListenSocket(m_events, m_socketMultiplexer, family);
}
