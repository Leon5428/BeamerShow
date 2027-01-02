#pragma once

#include "beamershow/pdf/pdf_renderer.h"

#include <wx/bitmap.h>
#include <wx/frame.h>
#include <wx/timer.h>

namespace beamershow {

class PresentationWindow final : public wxFrame {
public:
    PresentationWindow(std::unique_ptr<PdfRenderer> renderer, const wxBitmap& page);

private:
    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnRenderTimer(wxTimerEvent& event);

    std::unique_ptr<PdfRenderer> m_renderer;
    wxBitmap m_page;
    wxTimer m_renderTimer;
};

}  // namespace beamershow
