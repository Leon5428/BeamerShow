#pragma once

#include <wx/app.h>

namespace beamershow {

class App final : public wxApp {
public:
    bool OnInit() override;
};

}  // namespace beamershow
