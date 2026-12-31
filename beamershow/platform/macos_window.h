#pragma once

#if defined(__APPLE__)

class wxWindow;

namespace beamershow {

// Adds the native miniaturizable style bit to a borderless window.
void EnableNativeMinimize(wxWindow* window);

}  // namespace beamershow

#endif
