#ifndef LIN_IO_CORE_H
#define LIN_IO_CORE_H

#include "firelink/io_core.hpp"

namespace firelink
{
  namespace platform
  { 
    class LinIOCore : public IOCore
    {
      public:
      LinIOCore(const IOCoreConfig& config);
      ~LinIOCore() override;
      
      ErrorCode initialize() override;
      ErrorCode release() override;

      ErrorCode post_io_work(std::move_only_function<void()>&& func) override;
      ErrorCode post_user_work(std::move_only_function<void()>&& func) override;

      void run() override;
      void stop() override;

      private:
      IOCoreConfig conf_;
    };
  }
}

#endif /* LIN_IO_CORE_H */
