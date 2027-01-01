#include "beamershow/platform/macos_window.h"

#if defined(__APPLE__)

#import <Cocoa/Cocoa.h>

#include <wx/window.h>

namespace beamershow {

void EnableNativeMinimize(wxWindow* window) {
    if (window == nullptr) {
        return;
    }

    NSWindow* nativeWindow = window->MacGetTopLevelWindowRef();
    if (nativeWindow == nil) {
        return;
    }

    const NSWindowStyleMask style = nativeWindow.styleMask;
    if ((style & NSWindowStyleMaskMiniaturizable) == 0) {
        nativeWindow.styleMask = style | NSWindowStyleMaskMiniaturizable;
    }
}

}  // namespace beamershow

#endif
