#include "beamershow/windows/main_window.h"

#include <algorithm>
#include <cmath>

#include <wx/dcclient.h>
#include <wx/colour.h>
#include <wx/cursor.h>
#include <wx/display.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/panel.h>
#include <wx/pen.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/string.h>
#include <wx/utils.h>

namespace beamershow {
namespace {

enum class WindowControlKind {
    Minimize,
    Maximize,
    Close
};

constexpr int kTitleBarHeight = 38;
constexpr int kWindowControlWidth = 44;
constexpr int kWindowControlIconHalfSize = 7;
constexpr int kWindowControlIconPenWidth = 2;

int GetWindowControlIndex(wxWindow* titleBar,
                          wxWindow* source,
                          const wxPoint& localPosition) {
    const wxPoint titlePosition =
        titleBar->ScreenToClient(source->ClientToScreen(localPosition));
    const wxSize titleBarSize = titleBar->GetClientSize();
    const int controlWidth = titleBar->FromDIP(kWindowControlWidth);
    const int controlsStart = titleBarSize.x - controlWidth * 3;

    if (titlePosition.x < controlsStart || titlePosition.x >= titleBarSize.x ||
        titlePosition.y < 0 || titlePosition.y >= titleBarSize.y) {
        return -1;
    }

    return (titlePosition.x - controlsStart) / controlWidth;
}

}  // namespace

MainWindow::MainWindow()
    : wxFrame(nullptr,
              wxID_ANY,
              "BeamerShow",
              wxDefaultPosition,
              wxDefaultSize,
              wxBORDER_NONE | wxCLIP_CHILDREN) {
    const wxColour titleBarBackground(250, 251, 253);
    const wxColour brandTextColour(30, 41, 59);
    const wxColour navigationTextColour(51, 65, 85);
    const wxColour controlIconColour(71, 85, 105);
    const wxColour dividerColour(226, 232, 240);
    const wxColour workspaceBackground(245, 247, 250);

    constexpr double kGoldenRatioConjugate = 0.6180339887498948482;
    const wxDisplay display(this);
    if (display.IsOk()) {
        const wxRect screen = display.GetGeometry();
        const wxSize initialSize(
            static_cast<int>(std::lround(screen.width * kGoldenRatioConjugate)),
            static_cast<int>(std::lround(screen.height * kGoldenRatioConjugate)));
        const wxSize minimumSize = FromDIP(wxSize(800, 520));
        SetMinSize(wxSize(std::min(minimumSize.x, initialSize.x),
                          std::min(minimumSize.y, initialSize.y)));
        SetSize(initialSize);
        SetPosition(wxPoint(screen.x + (screen.width - initialSize.x) / 2,
                            screen.y + (screen.height - initialSize.y) / 2));
    } else {
        SetClientSize(FromDIP(wxSize(1120, 720)));
        SetMinSize(FromDIP(wxSize(800, 520)));
        Centre();
    }

    auto* rootPanel = new wxPanel(this);
    auto* rootSizer = new wxBoxSizer(wxVERTICAL);

    auto* titleBar = new wxPanel(rootPanel);
    m_titleBar = titleBar;
    titleBar->SetBackgroundColour(titleBarBackground);
    titleBar->SetBackgroundStyle(wxBG_STYLE_PAINT);
    titleBar->SetMinSize(FromDIP(wxSize(-1, kTitleBarHeight)));
    titleBar->Bind(wxEVT_PAINT, [this, titleBar, titleBarBackground,
                                 controlIconColour](wxPaintEvent&) {
        wxPaintDC dc(titleBar);
        dc.SetBackground(wxBrush(titleBarBackground));
        dc.Clear();

        const wxSize size = titleBar->GetClientSize();
        const int controlWidth = titleBar->FromDIP(kWindowControlWidth);
        const int iconHalfSize = titleBar->FromDIP(kWindowControlIconHalfSize);
        const int iconPenWidth = titleBar->FromDIP(kWindowControlIconPenWidth);
        const int iconCenterY = size.y / 2;

        for (int index = 0; index < 3; ++index) {
            const int left = size.x - controlWidth * (3 - index);
            const int centerX = left + controlWidth / 2;
            const bool hovered = index == m_hoveredWindowControl;
            const bool closeHovered =
                hovered && static_cast<WindowControlKind>(index) == WindowControlKind::Close;
            const wxColour iconBackground = closeHovered
                                                ? wxColour(220, 38, 38)
                                                : (hovered ? wxColour(231, 236, 243)
                                                           : titleBarBackground);
            const wxColour iconForeground = closeHovered
                                                ? wxColour(255, 255, 255)
                                                : (hovered ? wxColour(30, 41, 59)
                                                           : controlIconColour);

            if (hovered) {
                dc.SetPen(*wxTRANSPARENT_PEN);
                dc.SetBrush(wxBrush(iconBackground));
                dc.DrawRectangle(left, 0, controlWidth, size.y);
            }
            dc.SetPen(wxPen(iconForeground, iconPenWidth));
            dc.SetBrush(wxBrush(iconBackground));

            switch (static_cast<WindowControlKind>(index)) {
                case WindowControlKind::Minimize:
                    dc.DrawLine(centerX - iconHalfSize,
                                iconCenterY,
                                centerX + iconHalfSize,
                                iconCenterY);
                    break;
                case WindowControlKind::Maximize:
                    dc.DrawRectangle(centerX - iconHalfSize,
                                     iconCenterY - iconHalfSize,
                                     iconHalfSize * 2,
                                     iconHalfSize * 2);
                    break;
                case WindowControlKind::Close:
                    dc.DrawLine(centerX - iconHalfSize,
                                iconCenterY - iconHalfSize,
                                centerX + iconHalfSize,
                                iconCenterY + iconHalfSize);
                    dc.DrawLine(centerX + iconHalfSize,
                                iconCenterY - iconHalfSize,
                                centerX - iconHalfSize,
                                iconCenterY + iconHalfSize);
                    break;
            }
        }
    });

    auto* titleBarSizer = new wxBoxSizer(wxHORIZONTAL);

    auto* brand = new wxStaticText(titleBar, wxID_ANY, "BeamerShow");
    brand->SetForegroundColour(brandTextColour);
    wxFont brandFont = brand->GetFont();
    brandFont.SetPointSize(brandFont.GetPointSize() + 1);
    brandFont.SetWeight(wxFONTWEIGHT_BOLD);
    brand->SetFont(brandFont);
    titleBarSizer->Add(brand,
                       0,
                       wxLEFT | wxRIGHT | wxALIGN_CENTER_VERTICAL,
                       FromDIP(12));

    const wxString navigationLabels[] = {
        wxString::FromUTF8("文件"),
        wxString::FromUTF8("演示"),
        wxString::FromUTF8("导航"),
        wxString::FromUTF8("启动设置"),
        wxString::FromUTF8("帮助")
    };
    for (const wxString& label : navigationLabels) {
        auto* navigationItem = new wxStaticText(titleBar, wxID_ANY, label);
        navigationItem->SetForegroundColour(navigationTextColour);
        titleBarSizer->Add(navigationItem,
                           0,
                           wxLEFT | wxRIGHT | wxALIGN_CENTER_VERTICAL,
                           FromDIP(10));
    }
    titleBarSizer->AddStretchSpacer(1);

    titleBar->SetSizer(titleBarSizer);

    auto* workspacePanel = new wxPanel(rootPanel);
    workspacePanel->SetBackgroundColour(workspaceBackground);

    auto* titleBarDivider = new wxPanel(rootPanel);
    titleBarDivider->SetBackgroundColour(dividerColour);
    titleBarDivider->SetMinSize(FromDIP(wxSize(-1, 1)));

    rootSizer->Add(titleBar, 0, wxEXPAND);
    rootSizer->Add(titleBarDivider, 0, wxEXPAND);
    rootSizer->Add(workspacePanel, 1, wxEXPAND);
    rootPanel->SetSizer(rootSizer);

    auto* frameSizer = new wxBoxSizer(wxVERTICAL);
    frameSizer->Add(rootPanel, 1, wxEXPAND);
    SetSizer(frameSizer);
    Layout();

    const auto bindDragEvents = [this](wxWindow* window) {
        window->Bind(wxEVT_LEFT_DOWN, &MainWindow::OnHeaderMouseDown, this);
        window->Bind(wxEVT_LEFT_UP, &MainWindow::OnHeaderMouseUp, this);
        window->Bind(wxEVT_MOTION, &MainWindow::OnHeaderMouseMove, this);
    };
    bindDragEvents(titleBar);
    bindDragEvents(brand);
    titleBar->Bind(wxEVT_LEAVE_WINDOW, [this](wxMouseEvent&) {
        if (m_hoveredWindowControl != -1) {
            m_hoveredWindowControl = -1;
            m_titleBar->Refresh(false);
        }
    });

    const auto bindResizeEvents = [this](wxWindow* window) {
        window->Bind(wxEVT_LEFT_DOWN, &MainWindow::OnFrameMouseDown, this);
        window->Bind(wxEVT_LEFT_UP, &MainWindow::OnFrameMouseUp, this);
        window->Bind(wxEVT_MOTION, &MainWindow::OnFrameMouseMove, this);
    };
    bindResizeEvents(rootPanel);
    bindResizeEvents(workspacePanel);
}

int MainWindow::GetResizeEdges(wxWindow* source, const wxPoint& localPosition) const {
    if (IsMaximized() || m_isCustomMaximized) {
        return ResizeNone;
    }

    const int resizeZone = source->FromDIP(8);
    const wxPoint framePosition = source->ClientToScreen(localPosition) - GetPosition();
    const wxSize frameSize = GetSize();
    int edges = ResizeNone;

    if (framePosition.x <= resizeZone) {
        edges |= ResizeLeft;
    } else if (framePosition.x >= frameSize.x - resizeZone) {
        edges |= ResizeRight;
    }

    if (framePosition.y <= resizeZone) {
        edges |= ResizeTop;
    } else if (framePosition.y >= frameSize.y - resizeZone) {
        edges |= ResizeBottom;
    }

    return edges;
}

void MainWindow::ToggleMaximize() {
    if (m_isCustomMaximized) {
        m_isCustomMaximized = false;
        SetSize(m_restoreRect);
        return;
    }

    const wxDisplay display(this);
    if (!display.IsOk()) {
        return;
    }

    const wxRect workArea = display.GetClientArea();
    if (workArea.IsEmpty()) {
        return;
    }

    m_restoreRect = GetRect();
    SetSize(workArea);
    m_isCustomMaximized = true;
}

void MainWindow::BeginResize(wxWindow* source, int edges) {
    m_isDragging = false;
    m_resizeEdges = edges;
    m_resizeStartPointer = wxGetMousePosition();
    m_resizeStartRect = GetRect();
    if (!source->HasCapture()) {
        source->CaptureMouse();
    }
}

void MainWindow::ApplyResize() {
    const wxPoint delta = wxGetMousePosition() - m_resizeStartPointer;
    wxRect resized = m_resizeStartRect;
    const wxSize minimumSize = GetMinSize();

    if (m_resizeEdges & ResizeLeft) {
        resized.x += delta.x;
        resized.width -= delta.x;
        if (resized.width < minimumSize.x) {
            resized.width = minimumSize.x;
            resized.x = m_resizeStartRect.x + m_resizeStartRect.width - resized.width;
        }
    } else if (m_resizeEdges & ResizeRight) {
        resized.width = std::max(minimumSize.x, resized.width + delta.x);
    }

    if (m_resizeEdges & ResizeTop) {
        resized.y += delta.y;
        resized.height -= delta.y;
        if (resized.height < minimumSize.y) {
            resized.height = minimumSize.y;
            resized.y = m_resizeStartRect.y + m_resizeStartRect.height - resized.height;
        }
    } else if (m_resizeEdges & ResizeBottom) {
        resized.height = std::max(minimumSize.y, resized.height + delta.y);
    }

    SetSize(resized);
}

void MainWindow::SetResizeCursor(wxWindow* source, int edges) const {
    wxStockCursor cursor = wxCURSOR_ARROW;
    const bool horizontal = (edges & (ResizeLeft | ResizeRight)) != 0;
    const bool vertical = (edges & (ResizeTop | ResizeBottom)) != 0;

    if (horizontal && vertical) {
        const bool northWestSouthEast =
            ((edges & ResizeLeft) && (edges & ResizeTop)) ||
            ((edges & ResizeRight) && (edges & ResizeBottom));
        cursor = northWestSouthEast ? wxCURSOR_SIZENWSE : wxCURSOR_SIZENESW;
    } else if (horizontal) {
        cursor = wxCURSOR_SIZEWE;
    } else if (vertical) {
        cursor = wxCURSOR_SIZENS;
    }

    source->SetCursor(wxCursor(cursor));
}

void MainWindow::OnFrameMouseDown(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    const int edges = GetResizeEdges(source, event.GetPosition());
    if (edges != ResizeNone) {
        BeginResize(source, edges);
        return;
    }
    event.Skip();
}

void MainWindow::OnFrameMouseUp(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    if (m_resizeEdges != ResizeNone) {
        m_resizeEdges = ResizeNone;
        if (source->HasCapture()) {
            source->ReleaseMouse();
        }
        return;
    }
    event.Skip();
}

void MainWindow::OnFrameMouseMove(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    if (m_resizeEdges != ResizeNone && event.Dragging() && event.LeftIsDown()) {
        ApplyResize();
        return;
    }
    SetResizeCursor(source, GetResizeEdges(source, event.GetPosition()));
    event.Skip();
}

void MainWindow::OnHeaderMouseDown(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    const int controlIndex = GetWindowControlIndex(m_titleBar, source, event.GetPosition());
    if (controlIndex != -1) {
        m_pressedWindowControl = controlIndex;
        m_isDragging = false;
        if (!source->HasCapture()) {
            source->CaptureMouse();
        }
        return;
    }

    const int edges = GetResizeEdges(source, event.GetPosition());
    if (edges != ResizeNone) {
        BeginResize(source, edges);
        return;
    }

    const wxPoint pointerPosition = source->ClientToScreen(event.GetPosition());
    m_dragOffset = pointerPosition - GetPosition();
    m_isDragging = true;
    if (!source->HasCapture()) {
        source->CaptureMouse();
    }
    event.Skip();
}

void MainWindow::OnHeaderMouseUp(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    if (m_pressedWindowControl != -1) {
        const int pressedControl = m_pressedWindowControl;
        const int releasedControl =
            GetWindowControlIndex(m_titleBar, source, event.GetPosition());
        m_pressedWindowControl = -1;
        if (source->HasCapture()) {
            source->ReleaseMouse();
        }

        if (pressedControl == releasedControl) {
            switch (static_cast<WindowControlKind>(pressedControl)) {
                case WindowControlKind::Minimize:
                    Iconize(true);
                    break;
                case WindowControlKind::Maximize:
                    ToggleMaximize();
                    break;
                case WindowControlKind::Close:
                    Close();
                    break;
            }
        }
        return;
    }

    if (m_resizeEdges != ResizeNone) {
        m_resizeEdges = ResizeNone;
        if (source->HasCapture()) {
            source->ReleaseMouse();
        }
        return;
    }

    m_isDragging = false;
    if (source->HasCapture()) {
        source->ReleaseMouse();
    }
    event.Skip();
}

void MainWindow::OnHeaderMouseMove(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    const int controlIndex = GetWindowControlIndex(m_titleBar, source, event.GetPosition());
    if (controlIndex != m_hoveredWindowControl) {
        m_hoveredWindowControl = controlIndex;
        m_titleBar->Refresh(false);
    }

    if (m_resizeEdges != ResizeNone && event.Dragging() && event.LeftIsDown()) {
        ApplyResize();
        return;
    }

    if (m_isDragging && event.Dragging() && event.LeftIsDown() &&
        !IsMaximized() && !m_isCustomMaximized) {
        Move(wxGetMousePosition() - m_dragOffset);
        return;
    }
    if (controlIndex != -1) {
        source->SetCursor(wxCursor(wxCURSOR_ARROW));
        event.Skip();
        return;
    }

    SetResizeCursor(source, GetResizeEdges(source, event.GetPosition()));
    event.Skip();
}

}  // namespace beamershow
