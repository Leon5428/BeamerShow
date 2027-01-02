#include "beamershow/pdf/pdf_renderer.h"

#ifdef _WIN32
#include <wx/msw/wrapwin.h>  // HDC in PDFium's Windows API declarations.
#endif
#include <cpp/fpdf_scopers.h>
#include <fpdfview.h>

#include <algorithm>
#include <cmath>
#include <utility>

namespace beamershow {
namespace {

struct PdfiumLibrary {
    PdfiumLibrary() { FPDF_InitLibrary(); }
    ~PdfiumLibrary() { FPDF_DestroyLibrary(); }
};

wxString DocumentError(unsigned long code) {
    switch (code) {
        case FPDF_ERR_FILE:
            return wxString::FromUTF8("无法读取文件，请检查路径和访问权限。");
        case FPDF_ERR_PASSWORD:
            return wxString::FromUTF8("此 PDF 需要密码，当前预览不支持输入密码。");
        case FPDF_ERR_FORMAT:
            return wxString::FromUTF8("文件不是有效的 PDF，或文件已损坏。");
        default:
            return wxString::Format(wxString::FromUTF8("无法打开 PDF（错误码 %lu）。"), code);
    }
}

class PdfiumPage final : public PdfRenderer {
public:
    PdfiumPage(ScopedFPDFDocument document, ScopedFPDFPage page, double width, double height)
        : m_document(std::move(document)), m_page(std::move(page)),
          m_width(width), m_height(height) {}

    wxSize Fit(const wxSize& bounds) const override {
        if (bounds.x <= 0 || bounds.y <= 0) {
            return {0, 0};
        }
        const double scale = std::min(bounds.x / m_width, bounds.y / m_height);
        return {std::max(1, static_cast<int>(std::lround(m_width * scale))),
                std::max(1, static_cast<int>(std::lround(m_height * scale)))};
    }

    wxImage Render(const wxSize& size, wxString& error) const override;

private:
    // Destruction order matters: close the page before its document.
    ScopedFPDFDocument m_document;
    ScopedFPDFPage m_page;
    double m_width;
    double m_height;
};

}  // namespace

std::unique_ptr<PdfRenderer> PdfRenderer::OpenFirstPage(const wxString& path, wxString& error) {
    static const PdfiumLibrary library;
    error.clear();
    ScopedFPDFDocument document(FPDF_LoadDocument(path.utf8_str(), nullptr));
    if (!document) {
        error = DocumentError(FPDF_GetLastError());
        return {};
    }

    ScopedFPDFPage page(FPDF_LoadPage(document.get(), 0));
    if (!page) {
        error = wxString::FromUTF8("无法读取 PDF 第一页。");
        return {};
    }

    const double pageWidth = FPDF_GetPageWidthF(page.get());
    const double pageHeight = FPDF_GetPageHeightF(page.get());
    if (!std::isfinite(pageWidth) || !std::isfinite(pageHeight) ||
        pageWidth <= 0 || pageHeight <= 0) {
        error = wxString::FromUTF8("PDF 页面尺寸无效。");
        return {};
    }
    return std::make_unique<PdfiumPage>(std::move(document), std::move(page), pageWidth, pageHeight);
}

wxImage PdfiumPage::Render(const wxSize& size, wxString& error) const {
    error.clear();
    const int width = size.x;
    const int height = size.y;
    if (width <= 0 || height <= 0) {
        error = wxString::FromUTF8("预览区域尺寸无效。");
        return {};
    }
    wxImage image(width, height, false);
    if (!image.IsOk()) {
        error = wxString::FromUTF8("无法分配预览图像。");
        return {};
    }

    // wxImage owns tightly packed RGB pixels. Let PDFium write them directly.
    ScopedFPDFBitmap bitmap(FPDFBitmap_CreateEx(width, height, FPDFBitmap_BGR,
                                                 image.GetData(), width * 3));
    if (!bitmap || !FPDFBitmap_FillRect(bitmap.get(), 0, 0, width, height, 0xffffffff)) {
        error = wxString::FromUTF8("无法创建 PDF 渲染位图。");
        return {};
    }
    FPDF_RenderPageBitmap(bitmap.get(), m_page.get(), 0, 0, width, height, 0,
                          FPDF_REVERSE_BYTE_ORDER | FPDF_ANNOT);
    return image;
}

}  // namespace beamershow
