#include "plan/ItemContextMenu.hpp"

#include <utility>

#include <QAction>
#include <QPointer>

namespace velaryon::plan_window::plan::ItemContextMenu {

namespace {

/// Style du menu (repris de la maquette : plan_view_style.py).
const QString kMenuStyle = QStringLiteral(R"(
QMenu { background: #f7f6ee; color: #1a73e8; border: 1px solid #1a73e8; padding: 2px; }
QMenu::item { padding: 5px 26px; }
QMenu::item:selected { background: #dce9fb; }
QMenu::item:disabled { color: #a9c4ee; }
QMenu::separator { height: 1px; background: #1a73e8; margin: 4px 6px; }
)");

} // namespace

std::unique_ptr<QMenu> build(PlanViewModel& viewModel, std::uint64_t id,
                             std::function<void()> configure, QWidget& parent)
{
    // Pas de parent Qt : le std::unique_ptr est l'unique propriétaire.
    auto menu = std::make_unique<QMenu>();
    menu->setStyleSheet(kMenuStyle);
    // Le menu s'ouvre au-dessus du plan : il hérite de son style de police.
    menu->setFont(parent.font());

    QPointer<PlanViewModel> target(&viewModel);
    const auto addEntry = [&menu, &target, id](const QString& text, bool enabled,
                                               void (PlanViewModel::*slot)(std::uint64_t)) {
        QAction* action = menu->addAction(text);
        action->setEnabled(enabled);
        QObject::connect(action, &QAction::triggered, menu.get(), [target, id, slot] {
            if (!target.isNull()) {
                (target.data()->*slot)(id);
            }
        });
    };

    QAction* configureAction = menu->addAction(QObject::tr("Paramétrer la logique…"));
    configureAction->setEnabled(static_cast<bool>(configure));
    if (configure) {
        QObject::connect(configureAction, &QAction::triggered, menu.get(), std::move(configure));
    }
    menu->addSeparator();

    addEntry(QObject::tr("Mettre au premier plan"), viewModel.canBringToFront(id),
             &PlanViewModel::bringToFront);
    addEntry(QObject::tr("Avancer d'un cran"), viewModel.canBringForward(id),
             &PlanViewModel::bringForward);
    addEntry(QObject::tr("Reculer d'un cran"), viewModel.canSendBackward(id),
             &PlanViewModel::sendBackward);
    addEntry(QObject::tr("Mettre à l'arrière-plan"), viewModel.canSendToBack(id),
             &PlanViewModel::sendToBack);
    menu->addSeparator();
    addEntry(QObject::tr("Supprimer"), true, &PlanViewModel::removeWidget);

    return menu;
}

} // namespace velaryon::plan_window::plan::ItemContextMenu
