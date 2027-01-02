#include "beamershow/pdf/pdf_renderer.h"
#include "beamershow/windows/presentation_window.h"

#include <wx/app.h>
#include <wx/msgdlg.h>

namespace {

class PreviewApp final : public wxApp {
public:
    bool OnInit() override {
        SetAppName("BeamerShow");
        if (argc != 2) {
            wxMessageBox(wxString::FromUTF8("请将一个 PDF 拖到 BPreview.exe 上，或运行：\n"
                                           "BPreview.exe \"文件路径.pdf\""),
                         "BeamerShow", wxOK | wxICON_INFORMATION);
            return false;
        }

        wxString error;
        const wxImage image = beamershow::RenderFirstPage(argv[1], wxSize(960, 720), error);
        if (!image.IsOk()) {
            wxMessageBox(error, "BeamerShow", wxOK | wxICON_ERROR);
            return false;
        }

        auto* window = new beamershow::PresentationWindow(wxBitmap(image));
        window->Show();
        return true;
    }
};

}  // namespace

wxIMPLEMENT_APP(PreviewApp);
