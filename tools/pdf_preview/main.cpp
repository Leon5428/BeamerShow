#include "beamershow/pdf/pdf_renderer.h"
#include "beamershow/windows/presentation_window.h"

#include <wx/app.h>
#include <wx/msgdlg.h>

#include <utility>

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
        auto renderer = beamershow::PdfRenderer::OpenFirstPage(argv[1], error);
        wxBitmap page;
        if (renderer) {
            const wxImage image = renderer->Render(renderer->Fit({960, 720}), error);
            if (image.IsOk()) {
                page = wxBitmap(image);
            }
        }
        if (!page.IsOk()) {
            if (error.empty()) {
                error = wxString::FromUTF8("无法创建预览位图。");
            }
            wxMessageBox(error, "BeamerShow", wxOK | wxICON_ERROR);
            return false;
        }

        auto* window = new beamershow::PresentationWindow(std::move(renderer), page);
        window->Show();
        return true;
    }
};

}  // namespace

wxIMPLEMENT_APP(PreviewApp);
