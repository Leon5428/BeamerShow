#pragma once

#include <wx/image.h>

#include <memory>

namespace beamershow {

// The window owns a renderer without linking its drawing code to PDFium.
class PdfRenderer {
public:
    static std::unique_ptr<PdfRenderer> OpenFirstPage(const wxString& path, wxString& error);
    virtual ~PdfRenderer() = default;

    virtual wxSize Fit(const wxSize& bounds) const = 0;
    virtual wxImage Render(const wxSize& size, wxString& error) const = 0;
};

}  // namespace beamershow
