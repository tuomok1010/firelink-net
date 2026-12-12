#include "firelink/platform/linux/lin_socket.hpp"
#include "firelink/error_codes.hpp"

firelink::platform::LinSocket::LinSocket(std::shared_ptr<firelink::IOCore> io_core)
    : firelink::Socket(io_core)
{
  socket_ = -1;
  addr_family_ = AddressFamily::NotSupported;
  sock_type_ = SocketType::NotSupported;
  protocol_ = Protocol::NotSupported;
  is_bound_ = false;
}

firelink::platform::LinSocket::~LinSocket()
{
  // Close any IO related to this socket
}

firelink::ErrorCode firelink::platform::LinSocket::socket(AddressFamily addr_family,
                                                          SocketType sock_type, Protocol protocol)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::bind(const Endpoint& endpoint)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::listen(std::int32_t backlog)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::shutdown(ShutdownHow how)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::close()
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode
firelink::platform::LinSocket::set_socket_option(SocketOptionLevel level, SocketOption option,
                                                 std::span<const std::byte> value)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::get_socket_option(SocketOptionLevel level,
                                                                     SocketOption option,
                                                                     std::span<std::byte> value,
                                                                     std::size_t& value_size_out)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::get_sock_name(Endpoint& ep)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::get_peer_name(Endpoint& ep)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode
firelink::platform::LinSocket::accept(std::shared_ptr<firelink::Socket> accept_socket)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::connect(const Endpoint& dst)
{
  return ErrorCode::SystemError;
}

std::int32_t firelink::platform::LinSocket::recv(std::span<std::byte> buffer)
{
  return -1;
}
std::int32_t firelink::platform::LinSocket::recv_from(std::span<std::byte> buffer, Endpoint& peer)
{
  return -1;
}
std::int32_t firelink::platform::LinSocket::send(std::span<std::byte> data)
{
  return -1;
}
std::int32_t firelink::platform::LinSocket::send_to(std::span<std::byte> data, const Endpoint& dst)
{
  return -1;
}

firelink::ErrorCode firelink::platform::LinSocket::disconnect(int timeout_ms)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode
firelink::platform::LinSocket::start_accept(std::shared_ptr<firelink::Socket> accept_socket,
                                            std::shared_ptr<void> user_op_data,
                                            AcceptHandler handler)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::start_connect(const Endpoint& dst,
                                                                 std::shared_ptr<void> user_op_data,
                                                                 ConnectHandler handler)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::start_recv(std::span<std::byte> buffer,
                                                              std::shared_ptr<void> user_op_data,
                                                              ReadHandler handler)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::start_recv_from(
  std::span<std::byte> buffer, std::shared_ptr<void> user_op_data, ReadHandler handler)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::start_send(std::span<std::byte> data,
                                                              std::shared_ptr<void> user_op_data,
                                                              WriteHandler handler)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::start_send_to(std::span<std::byte> data,
                                                                 const Endpoint& dst,
                                                                 std::shared_ptr<void> user_op_data,
                                                                 WriteHandler handler)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinSocket::start_disconnect(
  bool reuse_socket, std::shared_ptr<void> user_op_data, DisconnectHandler handler)
{
  return ErrorCode::SystemError;
}
