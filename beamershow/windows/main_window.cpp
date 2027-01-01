#include "beamershow/windows/main_window.h"

#include <algorithm>
#include <cmath>

#include <wx/colour.h>
#include <wx/cursor.h>
#include <wx/dcbuffer.h>
#include <wx/display.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/panel.h>
#include <wx/pen.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/string.h>
#include <wx/utils.h>

#if defined(__WXGTK3__) && defined(__linux__)
#include <gtk/gtk.h>
#endif

#if defined(__APPLE__)
#include "beamershow/platform/macos_window.h"
#endif

namespace beamershow {
namespace {

enum class WindowControlKind {
    Minimize,
    Maximize,
    Close
};

constexpr int kTitleBarHeight = 38;
constexpr int kWindowControlCount = 3;
constexpr int kWindowControlWidth = 44;
constexpr int kWindowControlIconHalfSize = 7;
constexpr int kWindowControlIconPenWidth = 2;

#if defined(__WXGTK3__) && defined(__linux__)
constexpr long kFrameStyle = wxBORDER_NONE | wxCLIP_CHILDREN | wxRESIZE_BORDER | wxMAXIMIZE_BOX;
#else
constexpr long kFrameStyle = wxBORDER_NONE | wxCLIP_CHILDREN;
#endif

wxSize GetOpeningSize(const wxSize& screen) {
    constexpr double kGoldenRatioConjugate = 0.6180339887498948482;
    return wxSize(static_cast<int>(std::lround(screen.x * kGoldenRatioConjugate)),
                  static_cast<int>(std::lround(screen.y * kGoldenRatioConjugate)));
}

wxRect GetWindowControlRect(const wxSize& size, int index) {
    const int left = size.x * index / kWindowControlCount;
    const int right = size.x * (index + 1) / kWindowControlCount;
    return wxRect(left, 0, right - left, size.y);
}

}  // namespace

int MainWindow::GetWindowControlIndex(wxWindow* source, const wxPoint& localPosition) const {
    if (source != m_windowControls) {
        return -1;
    }
#if defined(__WXOSX_COCOA__)
    // Reserve only the resizable corner, not the entire top or right edge of the buttons.
    if (GetResizeEdges(source, localPosition) == (ResizeTop | ResizeRight)) {
        return -1;
    }
#endif
    const wxSize size = m_windowControls->GetClientSize();
    for (int index = 0; index < kWindowControlCount; ++index) {
        if (GetWindowControlRect(size, index).Contains(localPosition)) {
            return index;
        }
    }
    return -1;
}

MainWindow::MainWindow()
    : wxFrame(nullptr,
              wxID_ANY,
              "BeamerShow",
              wxDefaultPosition,
              wxDefaultSize,
              kFrameStyle) {
#if defined(__WXGTK3__) && defined(__linux__)
    // Let the compositor resize the window, but keep our own title bar and edges.
    gtk_window_set_decorated(GTK_WINDOW(GetHandle()), FALSE);
#endif
    const wxColour titleBarBackground(250, 251, 253);
    const wxColour brandTextColour(30, 41, 59);
    const wxColour navigationTextColour(51, 65, 85);
    const wxColour controlIconColour(71, 85, 105);
    const wxColour dividerColour(226, 232, 240);
    const wxColour workspaceBackground(245, 247, 250);

    const wxDisplay display(this);
    if (display.IsOk()) {
        const wxRect screen = display.GetGeometry();
        const wxSize initialSize = GetOpeningSize(screen.GetSize());
        ApplyOpeningSize(initialSize);
        SetPosition(wxPoint(screen.x + (screen.width - initialSize.x) / 2,
                            screen.y + (screen.height - initialSize.y) / 2));
    } else {
        SetClientSize(FromDIP(wxSize(1120, 720)));
        SetMinSize(FromDIP(wxSize(800, 520)));
        Centre();
    }

    auto* rootPanel = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                  wxTAB_TRAVERSAL | wxCLIP_CHILDREN);
    auto* rootSizer = new wxBoxSizer(wxVERTICAL);

    auto* titleBar = new wxPanel(rootPanel, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                 wxTAB_TRAVERSAL | wxCLIP_CHILDREN);
    titleBar->SetBackgroundColour(titleBarBackground);
    titleBar->SetMinSize(FromDIP(wxSize(-1, kTitleBarHeight)));
#ifdef __WXMSW__
    // Composite the header and its children together, not the entire workspace.
    titleBar->SetDoubleBuffered(true);
#endif

    // Move the controls as one fixed-size group instead of repainting the header.
    m_windowControls = new wxPanel(titleBar);
    m_windowControls->SetMinSize(wxSize(FromDIP(kWindowControlWidth) * kWindowControlCount,
                                        FromDIP(kTitleBarHeight)));
    m_windowControls->SetBackgroundStyle(wxBG_STYLE_PAINT);
    m_windowControls->Bind(wxEVT_PAINT, [this, titleBarBackground, controlIconColour](wxPaintEvent&) {
        wxAutoBufferedPaintDC dc(m_windowControls);
        dc.SetBackground(wxBrush(titleBarBackground));
        dc.Clear();

        const wxSize size = m_windowControls->GetClientSize();
        const int iconHalfSize = FromDIP(kWindowControlIconHalfSize);
        const int iconPenWidth = FromDIP(kWindowControlIconPenWidth);
        const int iconCenterY = size.y / 2;

        for (int index = 0; index < kWindowControlCount; ++index) {
            const wxRect rect = GetWindowControlRect(size, index);
            const int centerX = rect.x + rect.width / 2;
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
                dc.DrawRectangle(rect);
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
                case WindowControlKind::Maximize: {
                    const bool showRestore = m_isCustomMaximized || IsMaximized();
                    const int offset = showRestore ? FromDIP(4) : 0;
                    const int side = iconHalfSize * 2 - offset;
                    const int x = centerX - iconHalfSize;
                    const int y = iconCenterY - iconHalfSize;
                    if (showRestore) {
                        dc.DrawRectangle(x + offset, y, side, side);
                    }
                    dc.DrawRectangle(x, y + offset, side, side);
                    break;
                }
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
    titleBarSizer->Add(m_windowControls, 0, wxEXPAND);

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

#if defined(__APPLE__)
    // wxOSX does not mark borderless frames as miniaturizable by default.
    EnableNativeMinimize(this);
#endif

    const auto bindDragEvents = [this](wxWindow* window) {
        window->Bind(wxEVT_LEFT_DOWN, &MainWindow::OnHeaderMouseDown, this);
        window->Bind(wxEVT_LEFT_UP, &MainWindow::OnHeaderMouseUp, this);
        window->Bind(wxEVT_MOTION, &MainWindow::OnHeaderMouseMove, this);
    };
    bindDragEvents(titleBar);
    bindDragEvents(brand);
    bindDragEvents(m_windowControls);
    m_windowControls->Bind(wxEVT_LEAVE_WINDOW, [this](wxMouseEvent&) {
        if (m_hoveredWindowControl != -1) {
            m_hoveredWindowControl = -1;
            m_windowControls->Refresh(false);
        }
    });

    const auto bindResizeEvents = [this](wxWindow* window) {
        window->Bind(wxEVT_LEFT_DOWN, &MainWindow::OnFrameMouseDown, this);
        window->Bind(wxEVT_LEFT_UP, &MainWindow::OnFrameMouseUp, this);
        window->Bind(wxEVT_MOTION, &MainWindow::OnFrameMouseMove, this);
    };
    bindResizeEvents(rootPanel);
    bindResizeEvents(workspacePanel);

#if defined(__WXGTK3__) && defined(__linux__)
    // Before mapping, the window may have been assigned the default monitor.
    // Recheck once, using the full guest monitor in GTK logical coordinates.
    CallAfter([this] {
        if (!IsShownOnScreen() || IsMaximized() || IsIconized()) {
            return;
        }
        GdkWindow* window = gtk_widget_get_window(GTK_WIDGET(GetHandle()));
        if (!window) {
            return;
        }
        GdkMonitor* monitor = gdk_display_get_monitor_at_window(gdk_window_get_display(window), window);
        if (monitor) {
            GdkRectangle screen;
            gdk_monitor_get_geometry(monitor, &screen);
            if (screen.width > 0 && screen.height > 0) {
                ApplyOpeningSize(GetOpeningSize(wxSize(screen.width, screen.height)));
            }
        }
    });

    // GTK applies maximize/restore asynchronously. Repaint the icon on state changes.
    Bind(wxEVT_SIZE, [this, wasMaximized = IsMaximized()](wxSizeEvent& event) mutable {
        const bool maximized = IsMaximized();
        if (maximized != wasMaximized) {
            wasMaximized = maximized;
            m_windowControls->Refresh(false);
        }
        event.Skip();
    });
#endif
}

void MainWindow::ApplyOpeningSize(const wxSize& size) {
    const wxSize minimum = FromDIP(wxSize(800, 520));
    SetMinSize(wxSize(std::min(minimum.x, size.x), std::min(minimum.y, size.y)));
    if (GetSize() != size) {
        SetSize(size);
    }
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
#if defined(__WXGTK3__) && defined(__linux__)
    // Only the compositor knows the usable bounds and can restore the window position.
    Maximize(!IsMaximized());
#else
    if (m_isCustomMaximized) {
        m_isCustomMaximized = false;
        SetSize(m_restoreRect);
        m_windowControls->Refresh(false);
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
    m_isCustomMaximized = true;
    SetSize(workArea);
    m_windowControls->Refresh(false);
#endif
}

void MainWindow::BeginResize(wxWindow* source, int edges, const wxPoint& localPosition) {
    m_isDragging = false;
#if defined(__WXGTK3__) && defined(__linux__)
    // Wayland cannot apply a client-requested origin change for top/left resizing.
    // Start the native drag on the button press, before any wx mouse capture.
    GdkWindowEdge edge;
    switch (edges) {
        case ResizeLeft:                 edge = GDK_WINDOW_EDGE_WEST; break;
        case ResizeRight:                edge = GDK_WINDOW_EDGE_EAST; break;
        case ResizeTop:                  edge = GDK_WINDOW_EDGE_NORTH; break;
        case ResizeBottom:               edge = GDK_WINDOW_EDGE_SOUTH; break;
        case ResizeTop | ResizeLeft:     edge = GDK_WINDOW_EDGE_NORTH_WEST; break;
        case ResizeTop | ResizeRight:    edge = GDK_WINDOW_EDGE_NORTH_EAST; break;
        case ResizeBottom | ResizeLeft:  edge = GDK_WINDOW_EDGE_SOUTH_WEST; break;
        case ResizeBottom | ResizeRight: edge = GDK_WINDOW_EDGE_SOUTH_EAST; break;
        default: return;
    }
    const wxPoint point = source->ClientToScreen(localPosition);
    gtk_window_begin_resize_drag(GTK_WINDOW(GetHandle()), edge, GDK_BUTTON_PRIMARY,
                                 point.x, point.y, gtk_get_current_event_time());
#else
    m_resizeEdges = edges;
    m_resizeStartPointer = source->ClientToScreen(localPosition);
    m_resizeStartRect = GetRect();
    if (!source->HasCapture()) {
        source->CaptureMouse();
    }
#endif
}

void MainWindow::ApplyResize(const wxPoint& screenPosition) {
    const wxPoint delta = screenPosition - m_resizeStartPointer;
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

    if (resized != GetRect()) {
        SetSize(resized);
    }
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
        BeginResize(source, edges, event.GetPosition());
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
        ApplyResize(source->ClientToScreen(event.GetPosition()));
        return;
    }
    SetResizeCursor(source, GetResizeEdges(source, event.GetPosition()));
    event.Skip();
}

void MainWindow::OnHeaderMouseDown(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    const int controlIndex = GetWindowControlIndex(source, event.GetPosition());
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
        BeginResize(source, edges, event.GetPosition());
        return;
    }

    const wxPoint pointerPosition = source->ClientToScreen(event.GetPosition());
#if defined(__WXGTK3__) && defined(__linux__)
    // Wayland requires the compositor to start moving from the button press.
    if (!IsMaximized() && !m_isCustomMaximized) {
        gtk_window_begin_move_drag(GTK_WINDOW(GetHandle()), GDK_BUTTON_PRIMARY,
                                   pointerPosition.x, pointerPosition.y,
                                   gtk_get_current_event_time());
    }
#else
    m_dragOffset = pointerPosition - GetPosition();
    m_isDragging = true;
    if (!source->HasCapture()) {
        source->CaptureMouse();
    }
    event.Skip();
#endif
}

void MainWindow::OnHeaderMouseUp(wxMouseEvent& event) {
    auto* source = static_cast<wxWindow*>(event.GetEventObject());
    if (m_pressedWindowControl != -1) {
        const int pressedControl = m_pressedWindowControl;
        const int releasedControl = GetWindowControlIndex(source, event.GetPosition());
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
    const int controlIndex = GetWindowControlIndex(source, event.GetPosition());
    if (controlIndex != m_hoveredWindowControl) {
        m_hoveredWindowControl = controlIndex;
        m_windowControls->Refresh(false);
    }

    if (m_resizeEdges != ResizeNone && event.Dragging() && event.LeftIsDown()) {
        ApplyResize(source->ClientToScreen(event.GetPosition()));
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
