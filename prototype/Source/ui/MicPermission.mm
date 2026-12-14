#include "ui/MicPermission.h"

#import <AVFoundation/AVFoundation.h>

namespace santoyi
{

void requestMicrophone (std::function<void (bool)> done)
{
    auto* held = new std::function<void (bool)> (std::move (done));
    [AVCaptureDevice requestAccessForMediaType:AVMediaTypeAudio
                             completionHandler:^(BOOL granted) {
        if (*held)
            (*held) (granted == YES);
        delete held;
    }];
}

} // namespace santoyi
