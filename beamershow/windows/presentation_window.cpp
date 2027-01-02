#include "beamershow/windows/presentation_window.h"

#include <wx/dcbuffer.h>

namespace beamershow {

PresentationWindow::PresentationWindow(const wxBitmap& page)
    : wxFrame(nullptr, wxID_ANY, "BeamerShow"), m_page(page) {
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetClientSize(m_page.GetSize());
    Bind(wxEVT_PAINT, &PresentationWindow::OnPaint, this);
}

void PresentationWindow::OnPaint(wxPaintEvent&) {
    wxAutoBufferedPaintDC dc(this);
    dc.SetBackground(wxBrush(GetBackgroundColour()));
    dc.Clear();
    dc.DrawBitmap(m_page, 0, 0, false);
}

}  // namespace beamershow
