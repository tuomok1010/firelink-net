#ifndef LIN_SOCKET_H
#define LIN_SOCKET_H

#include "firelink/socket.hpp"

namespace firelink
{
namespace platform
{
class LinSocket : public Socket, public std::enable_shared_from_this<LinSocket>
{
  public:
  LinSocket(std::shared_ptr<firelink::IOCore> io_core);
  ~LinSocket() override;

  // Synchronous API
  ErrorCode socket(AddressFamily addr_family, SocketType sock_type, Protocol protocol) override;
  ErrorCode bind(const Endpoint& endpoint) override;
  ErrorCode listen(std::int32_t backlog) override;
  ErrorCode shutdown(ShutdownHow how) override;
  ErrorCode close() override;

  ErrorCode set_socket_option(SocketOptionLevel level, SocketOption option,
                              std::span<const std::byte> value) override;

  ErrorCode get_socket_option(SocketOptionLevel level, SocketOption option,
                              std::span<std::byte> value, std::size_t& value_size_out) override;

  ErrorCode get_sock_name(Endpoint& ep) override;
  ErrorCode get_peer_name(Endpoint& ep) override;

  bool is_valid() const override
  {
    return socket_ == -1 ? false : true;
  }

  ErrorCode accept(std::shared_ptr<firelink::Socket> accept_socket) override;
  ErrorCode connect(const Endpoint& dst) override;
  std::int32_t recv(std::span<std::byte> buffer) override;
  std::int32_t recv_from(std::span<std::byte> buffer, Endpoint& peer) override;
  std::int32_t send(std::span<std::byte> data) override;
  std::int32_t send_to(std::span<std::byte> data, const Endpoint& dst) override;
  ErrorCode disconnect(int timeout_ms) override;

  public:
  // Asynchronous API
  ErrorCode start_accept(std::shared_ptr<firelink::Socket> accept_socket,
                         std::shared_ptr<void> user_op_data = nullptr,
                         AcceptHandler handler = AcceptHandler{}) override;

  ErrorCode start_connect(const Endpoint& dst, std::shared_ptr<void> user_op_data = nullptr,
                          ConnectHandler handler = ConnectHandler{}) override;

  ErrorCode start_recv(std::span<std::byte> buffer, std::shared_ptr<void> user_op_data = nullptr,
                       ReadHandler handler = ReadHandler{}) override;

  ErrorCode start_recv_from(std::span<std::byte> buffer,
                            std::shared_ptr<void> user_op_data = nullptr,
                            ReadHandler handler = ReadHandler{}) override;

  ErrorCode start_send(std::span<std::byte> data, std::shared_ptr<void> user_op_data = nullptr,
                       WriteHandler handler = WriteHandler{}) override;

  ErrorCode start_send_to(std::span<std::byte> data, const Endpoint& dst,
                          std::shared_ptr<void> user_op_data = nullptr,
                          WriteHandler handler = WriteHandler{}) override;

  ErrorCode start_disconnect(bool reuse_socket, std::shared_ptr<void> user_op_data = nullptr,
                             DisconnectHandler handler = DisconnectHandler{}) override;
};
} // namespace platform
} // namespace firelink

#endif /* LIN_SOCKET_H */
