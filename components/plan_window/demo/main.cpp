/**
 * @file main.cpp
 * @brief Démo de plan_window : le plan seul, avec trois afficheurs factices.
 *
 * À essayer : mode édition, palette, glisser-déposer, redimensionnement,
 * ordre d'empilement, menu contextuel, et les deux cas de logique :
 * - « Widget 1 » / « Widget 2 » : logique paramétrable, fenêtre de logique sans page ;
 * - « Widget 3 » : pas de logique, double-clic sans effet, « Paramétrer » grisé.
 */

#include <memory>

#include <QApplication>
#include <QMainWindow>
#include <QObject>
#include <QPointF>
#include <QtDebug>

#include "DemoWidgets.hpp"
#include "velaryon/plan_window/PlanWindow.hpp"
#include "velaryon/plan_window/plan/PlanViewModel.hpp"
#include "velaryon/plan_window/widget_catalog/PlanWidgetFactoryRegistry.hpp"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    auto registry = std::make_shared<velaryon::plan_window::widget_catalog::PlanWidgetFactoryRegistry>();
    velaryon::core::Result<bool, QString> registered{velaryon::plan_window::demo::registerDemoWidgets(*registry)};
    if (registered.is_err()) {
        qWarning().noquote() << registered.unwrap_err();
    }

    velaryon::plan_window::plan::PlanViewModel planViewModel(registry, nullptr);
    for (const auto& [typeId, center] : {std::pair{QStringLiteral("demo.Widget 1"), QPointF(-160, 0)},
                                         std::pair{QStringLiteral("demo.Widget 3"), QPointF(160, 0)}}) {
        velaryon::core::Result<std::uint64_t, QString> placed{planViewModel.addWidget(typeId, center)};
        if (placed.is_err()) {
            qWarning().noquote() << placed.unwrap_err();
        }
    }

    QMainWindow window;
    window.setWindowTitle(QObject::tr("Démo plan_window"));
    // Aucune page : la fenêtre de logique s'ouvre vide pour les afficheurs paramétrables.
    window.setCentralWidget(new velaryon::plan_window::PlanWindow(planViewModel, registry, {}, {}, &window));
    window.resize(900, 560);
    window.show();
    return app.exec();
}
