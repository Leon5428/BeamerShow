#pragma once

#include <wx/bitmap.h>
#include <wx/frame.h>

namespace beamershow {

class PresentationWindow final : public wxFrame {
public:
    explicit PresentationWindow(const wxBitmap& page);

private:
    void OnPaint(wxPaintEvent& event);

    wxBitmap m_page;
};

}  // namespace beamershow
