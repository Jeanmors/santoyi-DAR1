#pragma once

#include <functional>

namespace santoyi
{

// done runs on the system thread, not the message thread.
void requestMicrophone (std::function<void (bool granted)> done);

} // namespace santoyi
