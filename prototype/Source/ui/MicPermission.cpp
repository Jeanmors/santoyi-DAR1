#include "ui/MicPermission.h"

namespace santoyi
{

void requestMicrophone (std::function<void (bool)> done)
{
    if (done)
        done (true);
}

} // namespace santoyi
