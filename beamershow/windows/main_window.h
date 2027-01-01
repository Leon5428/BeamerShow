#pragma once

#include <wx/frame.h>
#include <wx/gdicmn.h>

class wxMouseEvent;

namespace beamershow {

class MainWindow final : public wxFrame {
public:
    MainWindow();

private:
    enum ResizeEdge {
        ResizeNone = 0,
        ResizeLeft = 1,
        ResizeRight = 2,
        ResizeTop = 4,
        ResizeBottom = 8
    };

    void ApplyOpeningSize(const wxSize& size);
    int GetWindowControlIndex(wxWindow* source, const wxPoint& localPosition) const;
    int GetResizeEdges(wxWindow* source, const wxPoint& localPosition) const;
    void ToggleMaximize();
    void BeginResize(wxWindow* source, int edges, const wxPoint& localPosition);
    void ApplyResize(const wxPoint& screenPosition);
    void SetResizeCursor(wxWindow* source, int edges) const;
    void OnFrameMouseDown(wxMouseEvent& event);
    void OnFrameMouseUp(wxMouseEvent& event);
    void OnFrameMouseMove(wxMouseEvent& event);
    void OnHeaderMouseDown(wxMouseEvent& event);
    void OnHeaderMouseUp(wxMouseEvent& event);
    void OnHeaderMouseMove(wxMouseEvent& event);

    wxPoint m_dragOffset;
    wxPoint m_resizeStartPointer;
    wxRect m_resizeStartRect;
    wxRect m_restoreRect;
    wxWindow* m_windowControls = nullptr;
    int m_resizeEdges = ResizeNone;
    int m_hoveredWindowControl = -1;
    int m_pressedWindowControl = -1;
    bool m_isCustomMaximized = false;
    bool m_isDragging = false;
};

}  // namespace beamershow
