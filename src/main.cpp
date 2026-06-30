#include "database/DatabaseManager.h"
#include "widgets/MainWindow.h"
#include "widgets/SetupWizard.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("ScholarSync");
    QApplication::setOrganizationName("ScholarSync");
    QApplication::setApplicationVersion("1.0.0");

    if (!DatabaseManager::instance().initialize()) {
        QMessageBox::critical(nullptr, "ScholarSync", "Could not initialize the SQLite database.");
        return 1;
    }

    if (!DatabaseManager::instance().profileExists()) {
        SetupWizard wizard;
        if (wizard.exec() != QDialog::Accepted) {
            return 0;
        }
    }

    MainWindow window;
    window.show();
    return app.exec();
}
