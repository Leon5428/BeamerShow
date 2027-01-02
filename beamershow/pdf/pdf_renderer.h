#pragma once

#include <wx/image.h>

namespace beamershow {

// Returns an invalid image and sets error if the first page cannot be read.
wxImage RenderFirstPage(const wxString& path, const wxSize& bounds, wxString& error);

}  // namespace beamershow
