#include "firelink/endpoint.hpp"

#ifdef _WIN32
#include <in6addr.h>
#include <ws2ipdef.h>
#include <WinSock2.h>
#include <WS2tcpip.h>
#elif defined(__linux__)
#include <arpa/inet.h>
#endif

#include <cstring>
#include <algorithm>

std::string firelink::inet_ntop(const IPv4Address& addr)
{
  // Convert into a string
  char buf[INET_ADDRSTRLEN]{};

  if (::inet_ntop(AF_INET, addr.bytes.data(), buf, INET_ADDRSTRLEN) == nullptr)
    return {};

  return std::string(buf);
}

std::string firelink::inet_ntop(const IPv6Address& addr)
{
  char buf[INET6_ADDRSTRLEN]{};
  if (::inet_ntop(AF_INET6, addr.bytes.data(), buf, INET6_ADDRSTRLEN) == nullptr)
    return {};

  return std::string(buf);
}

std::string firelink::inet_ntop(const Endpoint& endpoint)
{
  if (endpoint.family() == AddressFamily::IPv4)
    return firelink::inet_ntop(endpoint.ipv4()) + ":" + std::to_string(endpoint.port());
  else if (endpoint.family() == AddressFamily::IPv6)
    return "[" + firelink::inet_ntop(endpoint.ipv6()) + "]" + ":" + std::to_string(endpoint.port());
  else
    return {};
}

firelink::ErrorCode firelink::inet_pton(std::string_view str, IPv4Address& out)
{
  std::string trimmed_addr{};
  // std::string trimmed_port{};

  size_t pos = str.rfind(':');
  if (pos != std::string_view::npos && pos > str.find_last_of('.'))
  {
    // trim addr and port from str
    trimmed_addr = std::string(str.substr(0, pos));
    // trimmed_port = std::string(str.substr(pos + 1));

    // In case we needed the port
    // std::uint16_t port = static_cast<std::uint16_t>(std::stoi(trimmed_port, &pos));
    // TODO check stoi errors?
  }
  else
  {
    trimmed_addr = std::string(str);
  }

  int res = ::inet_pton(AF_INET, trimmed_addr.data(), out.bytes.data());
  if (res != 1)
  {
    return ErrorCode::SystemError;
  }

  return ErrorCode::Success;
}

firelink::ErrorCode firelink::inet_pton(std::string_view str, IPv6Address& out)
{
  std::string trimmed_addr{};
  // std::string trimmed_port{};

  size_t pos = str.rfind(':');
  if (pos != std::string_view::npos && pos > str.rfind(']'))
  {
    // trim addr and port from str
    trimmed_addr = std::string(str.substr(0, pos));
    // trimmed_port = std::string(str.substr(pos + 1));

    // trim brackets from around addr ("[addr]")
    trimmed_addr.erase(0, 1);
    trimmed_addr.pop_back();

    // In case we needed the port
    // std::uint16_t port = static_cast<std::uint16_t>(std::stoi(trimmed_port, &pos));
    // TODO check stoi errors?
  }
  else
  {
    trimmed_addr = std::string(str);
  }

  sockaddr_in6 addr{};
  int res = ::inet_pton(AF_INET6, trimmed_addr.data(), &addr.sin6_addr);
  if (res != 1)
  {
    return ErrorCode::SystemError;
  }

  std::memcpy(out.bytes.data(), &addr.sin6_addr, 16);
  return ErrorCode::Success;
}

firelink::ErrorCode firelink::inet_pton(AddressFamily family, std::string_view str, Endpoint& out)
{
  std::string trimmed_port{};
  std::string trimmed_addr{};
  std::uint16_t port{};

  if (family == AddressFamily::IPv4)
  {
    size_t pos = str.rfind(':');
    if (pos != std::string_view::npos && pos > str.find_last_of('.'))
    {
      trimmed_addr = std::string(str.substr(0, pos));
      trimmed_port = std::string(str.substr(pos + 1));

      port = static_cast<std::uint16_t>(std::stoi(trimmed_port, &pos));
      // TODO check stoi errors?
    }
    else
    {
      trimmed_addr = std::string(str);
    }

    firelink::IPv4Address addr{};
    int res = ::inet_pton(AF_INET, trimmed_addr.data(), addr.bytes.data());
    if (res != 1)
    {
      return ErrorCode::SystemError;
    }

    out = Endpoint(addr, port);
    return ErrorCode::Success;
  }

  else if (family == AddressFamily::IPv6)
  {
    size_t pos = str.rfind(':');
    if (pos != std::string_view::npos && pos > str.rfind(']'))
    {
      // trim port from string
      trimmed_addr = std::string(str.substr(0, pos));
      trimmed_port = std::string(str.substr(pos + 1));

      // trim brackets from around addr ("[addr]")
      trimmed_addr.erase(0, 1);
      trimmed_addr.pop_back();

      port = static_cast<std::uint16_t>(std::stoi(trimmed_port, &pos));
      // TODO check stoi errors?
    }
    else
    {
      trimmed_addr = std::string(str);
    }

    firelink::IPv6Address addr{};
    int res = ::inet_pton(AF_INET6, trimmed_addr.data(), addr.bytes.data());
    if (res != 1)
    {
      return ErrorCode::SystemError;
    }

    out = Endpoint(addr, port);
    return ErrorCode::Success;
  }

  return ErrorCode::AddressFamilyNotSupported;
}

// NOTE: Only supports IPv6 and IPv4 checks! Crude! TODO: make better
firelink::AddressFamily firelink::str_to_family(std::string_view str)
{
  // Check if addr contains >1 ":" symbols --> IPv6, else --> IPv4
  int count = std::count(str.begin(), str.end(), ':');
  if (count > 1)
    return AddressFamily::IPv6;
  else
    return AddressFamily::IPv4;

  // return AddressFamily::NotSupported;
}

firelink::ErrorCode firelink::map_ipv4_to_ipv6(const IPv4Address& in, IPv6Address& out)
{
  auto& ob = out.bytes;
  auto& ib = in.bytes;

  std::fill(ob.begin(), ob.end(), 0);

  ob[10] = 0xff;
  ob[11] = 0xff;

  ob[12] = ib[0];
  ob[13] = ib[1];
  ob[14] = ib[2];
  ob[15] = ib[3];

  return ErrorCode::Success;
}

firelink::ErrorCode firelink::map_ipv4_to_ipv6(const Endpoint& in, Endpoint& out)
{
  if (in.family() != AddressFamily::IPv4)
  {
    return ErrorCode::AddressFamilyNotSupported;
  }

  IPv6Address mapped{};
  ErrorCode err = firelink::map_ipv4_to_ipv6(in.ipv4(), mapped);
  out = Endpoint(mapped, in.port());

  return err;
}
