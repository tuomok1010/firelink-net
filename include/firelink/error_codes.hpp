#ifndef SOCKET_ERROR_CODES_H
#define SOCKET_ERROR_CODES_H

#ifdef _WIN32
#include <winerror.h>
#elif defined(__linux__)
#include <sys/socket.h>
#include <errno.h>
#include <netdb.h>
#endif

namespace firelink
{
  enum class ErrorCode : int
  {
    Success,
    PlatformNotSupported,
    SystemError,

    NotInitialized,
    NotSupported,
    ProcLimitReached,

    WouldBlock,
    InProgress,
    AlreadyInProgress,

    NotASocket,
    DestinationAddressRequired,
    MessageTooLong,
    WrongProtocol,
    ProtocolOptionUnavailable,
    ProtocolNotSupported,
    SocketTypeNotSupported,
    OperationNotSupported,
    AddressFamilyNotSupported,

    AddressInUse,
    AddressNotAvailable,

    NetworkDown,
    NetworkUnreachable,
    NetworkReset,
    ConnectionAborted,
    ConnectionReset,
    NoBufferSpace,

    AlreadyConnected,
    NotConnected,
    SocketShutdown,

    TimedOut,
    ConnectionRefused,

    HostNotFound,
    HostDown,
    HostUnreachable,

    InvalidArgument
  };


#ifdef _WIN32
  inline ErrorCode map_error_code(int err)
  {
    switch (err)
    {
      case NO_ERROR:           return ErrorCode::Success;
      case WSANOTINITIALISED:  return ErrorCode::NotInitialized;
      case WSAVERNOTSUPPORTED: return ErrorCode::NotSupported;
      case WSAEPROCLIM:        return ErrorCode::ProcLimitReached;
    
      case WSAEWOULDBLOCK:     return ErrorCode::WouldBlock;
      case WSAEINPROGRESS:     return ErrorCode::InProgress;
      case WSAEALREADY:        return ErrorCode::AlreadyInProgress;

      case WSAENOTSOCK:        return ErrorCode::NotASocket;
      case WSAEDESTADDRREQ:    return ErrorCode::DestinationAddressRequired;
      case WSAEMSGSIZE:        return ErrorCode::MessageTooLong;
      case WSAEPROTOTYPE:      return ErrorCode::WrongProtocol;
      case WSAENOPROTOOPT:     return ErrorCode::ProtocolOptionUnavailable;
      case WSAEPROTONOSUPPORT: return ErrorCode::ProtocolNotSupported;
      case WSAESOCKTNOSUPPORT: return ErrorCode::SocketTypeNotSupported;
      case WSAEOPNOTSUPP:      return ErrorCode::OperationNotSupported;
      case WSAEAFNOSUPPORT:    return ErrorCode::AddressFamilyNotSupported;

      case WSAEADDRINUSE:      return ErrorCode::AddressInUse;
      case WSAEADDRNOTAVAIL:   return ErrorCode::AddressNotAvailable;

      case WSAENETDOWN:        return ErrorCode::NetworkDown;
      case WSAENETUNREACH:     return ErrorCode::NetworkUnreachable;
      case WSAENETRESET:       return ErrorCode::NetworkReset;
      case WSAECONNABORTED:    return ErrorCode::ConnectionAborted;
      case WSAECONNRESET:      return ErrorCode::ConnectionReset;
      case WSAENOBUFS:         return ErrorCode::NoBufferSpace;

      case WSAEISCONN:         return ErrorCode::AlreadyConnected;
      case WSAENOTCONN:        return ErrorCode::NotConnected;
      case WSAESHUTDOWN:       return ErrorCode::SocketShutdown;

      case WSAETIMEDOUT:       return ErrorCode::TimedOut;
      case WSAECONNREFUSED:    return ErrorCode::ConnectionRefused;

      case WSAHOST_NOT_FOUND:  return ErrorCode::HostNotFound;
      case WSAEHOSTDOWN:       return ErrorCode::HostDown;
      case WSAEHOSTUNREACH:    return ErrorCode::HostUnreachable;
      case WSAEINVAL:          return ErrorCode::InvalidArgument;
      default:                 return ErrorCode::SystemError;
    }
  }
#elif defined(__linux__)
  inline ErrorCode map_error_code(int err)
  {
    switch (err)
    {
      case 0:                  return ErrorCode::Success;
	// case ENOSYS:             return ErrorCode::NotInitialized;   // Weak approximation...TODO: delete?
	// case ENOTSUP:            return ErrorCode::NotSupported;     // Weak approximation...TODO: delete?
	// case EAGAIN:             return ErrorCode::ProcLimitReached; // Weak approximation...TODO: delete?
    
      case EWOULDBLOCK:        return ErrorCode::WouldBlock;
      case EINPROGRESS:        return ErrorCode::InProgress;
      case EALREADY:           return ErrorCode::AlreadyInProgress;

      case ENOTSOCK:           return ErrorCode::NotASocket;
      case EDESTADDRREQ:       return ErrorCode::DestinationAddressRequired;
      case EMSGSIZE:           return ErrorCode::MessageTooLong;
      case EPROTOTYPE:         return ErrorCode::WrongProtocol;
      case ENOPROTOOPT:        return ErrorCode::ProtocolOptionUnavailable;
      case EPROTONOSUPPORT:    return ErrorCode::ProtocolNotSupported;
      case ESOCKTNOSUPPORT:    return ErrorCode::SocketTypeNotSupported;
      case EOPNOTSUPP:         return ErrorCode::OperationNotSupported;
      case EAFNOSUPPORT:       return ErrorCode::AddressFamilyNotSupported;

      case EADDRINUSE:         return ErrorCode::AddressInUse;
      case EADDRNOTAVAIL:      return ErrorCode::AddressNotAvailable;

      case ENETDOWN:           return ErrorCode::NetworkDown;
      case ENETUNREACH:        return ErrorCode::NetworkUnreachable;
      case ENETRESET:          return ErrorCode::NetworkReset;
      case ECONNABORTED:       return ErrorCode::ConnectionAborted;
      case ECONNRESET:         return ErrorCode::ConnectionReset;
      case ENOBUFS:            return ErrorCode::NoBufferSpace;

      case EISCONN:            return ErrorCode::AlreadyConnected;
      case ENOTCONN:           return ErrorCode::NotConnected;
      case ESHUTDOWN:          return ErrorCode::SocketShutdown;

      case ETIMEDOUT:          return ErrorCode::TimedOut;
      case ECONNREFUSED:       return ErrorCode::ConnectionRefused;

      case HOST_NOT_FOUND:     return ErrorCode::HostNotFound;
      case EHOSTDOWN:          return ErrorCode::HostDown;
      case EHOSTUNREACH:       return ErrorCode::HostUnreachable;
      case EINVAL:             return ErrorCode::InvalidArgument;
      default:                 return ErrorCode::SystemError;
    }
  }
#endif
} // namespace firelink

#endif /* SOCKET_ERROR_CODES_H */
