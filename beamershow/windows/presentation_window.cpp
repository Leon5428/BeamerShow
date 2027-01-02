#include "beamershow/windows/presentation_window.h"

#include <wx/dcbuffer.h>
#include <wx/log.h>

#include <utility>

namespace beamershow {

PresentationWindow::PresentationWindow(std::unique_ptr<PdfRenderer> renderer, const wxBitmap& page)
    : wxFrame(nullptr, wxID_ANY, "BeamerShow"), m_renderer(std::move(renderer)),
      m_page(page), m_renderTimer(this) {
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    Bind(wxEVT_PAINT, &PresentationWindow::OnPaint, this);
    Bind(wxEVT_SIZE, &PresentationWindow::OnSize, this);
    Bind(wxEVT_TIMER, &PresentationWindow::OnRenderTimer, this, m_renderTimer.GetId());
    SetClientSize(m_page.GetSize());
}

void PresentationWindow::OnSize(wxSizeEvent& event) {
    event.Skip();
    m_renderTimer.Stop();
    const wxSize target = m_renderer->Fit(GetClientSize());
    if (IsIconized() || target.x <= 0 || target.y <= 0) {
        return;
    }
    Refresh(false);
    // Reuse the last bitmap during a drag, then render once at the final resolution.
    if (target != m_page.GetSize()) {
        m_renderTimer.StartOnce(120);
    }
}

void PresentationWindow::OnRenderTimer(wxTimerEvent&) {
    const wxSize target = m_renderer->Fit(GetClientSize());
    if (IsIconized() || target.x <= 0 || target.y <= 0 || target == m_page.GetSize()) {
        return;
    }
    wxString error;
    const wxImage image = m_renderer->Render(target, error);
    if (!image.IsOk()) {
        wxLogDebug("%s", error);
        return;
    }
    const wxBitmap bitmap(image);
    if (bitmap.IsOk()) {
        m_page = bitmap;
        Refresh(false);
    }
}

void PresentationWindow::OnPaint(wxPaintEvent&) {
    wxAutoBufferedPaintDC dc(this);
    dc.SetBackground(*wxBLACK_BRUSH);
    dc.Clear();
    const wxSize client = GetClientSize();
    const wxSize target = m_renderer->Fit(client);
    if (target.x <= 0 || target.y <= 0) {
        return;
    }
    const wxPoint origin((client.x - target.x) / 2, (client.y - target.y) / 2);
    if (target == m_page.GetSize()) {
        dc.DrawBitmap(m_page, origin, false);
    } else {
        wxMemoryDC source(m_page);
        dc.StretchBlit(origin, target, &source, wxPoint(0, 0), m_page.GetSize());
    }
}

}  // namespace beamershow
