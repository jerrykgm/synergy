/*
 * Deskflow / Synergy -- mouse and keyboard sharing utility
 */

#pragma once

#include "net/ISocketFactory.h"
#include "net/LanMouseFFI.h"

class IEventQueue;
class SocketMultiplexer;

class P2PSocketFactory : public ISocketFactory
{
public:
  P2PSocketFactory(IEventQueue *events, SocketMultiplexer *socketMultiplexer, uint16_t port = 4242);
  virtual ~P2PSocketFactory();

  IDataSocket *create(bool secure, IArchNetwork::EAddressFamily family = IArchNetwork::kINET) const override;
  IListenSocket *createListen(bool secure, IArchNetwork::EAddressFamily family = IArchNetwork::kINET) const override;

private:
  IEventQueue *m_events;
  SocketMultiplexer *m_socketMultiplexer;
  uint16_t m_port;
};
