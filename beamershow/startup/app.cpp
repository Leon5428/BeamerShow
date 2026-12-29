#include "beamershow/startup/app.h"

#include "beamershow/windows/main_window.h"

namespace beamershow {

bool App::OnInit() {
    SetAppName("BeamerShow");

    auto* mainWindow = new MainWindow();
    mainWindow->Show(true);
    return true;
}

}  // namespace beamershow
