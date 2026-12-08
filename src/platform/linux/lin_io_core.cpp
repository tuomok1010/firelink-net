#include "firelink/platform/linux/lin_io_core.hpp"
#include "firelink/platform/linux/lin_socket.hpp"
#include <iostream>

firelink::platform::LinIOCore::LinIOCore(const IOCoreConfig& config) :
  conf_(config)
{
  
}

firelink::platform::LinIOCore::~LinIOCore()
{
  
}

firelink::ErrorCode firelink::platform::LinIOCore::initialize()
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinIOCore::release()
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinIOCore::post_io_work(std::move_only_function<void()>&& func)
{
  return ErrorCode::SystemError;
}

firelink::ErrorCode firelink::platform::LinIOCore::post_user_work(std::move_only_function<void()>&& func)
{
  return ErrorCode::SystemError;
}

void firelink::platform::LinIOCore::run()
{
}

void firelink::platform::LinIOCore::stop()
{

}
