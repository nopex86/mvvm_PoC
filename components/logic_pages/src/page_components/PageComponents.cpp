#include "page_components/PageComponents.hpp"

namespace velaryon::logic_pages::page_components::PageComponents {

QLabel& makeLabel(const QString& text, int width, QWidget& parent)
{
    auto* label = new QLabel(text, &parent);  // possédé par le parent Qt
    if (width > 0) {
        label->setFixedWidth(width);
    }
    return *label;
}

QComboBox& makeCombo(QWidget& parent)
{
    auto* combo = new QComboBox(&parent);  // possédé par le parent Qt
    combo->setMinimumWidth(COMBO_WIDTH);
    combo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    // Largeur souhaitée = texte le plus long : la fenêtre s'ouvre assez large pour le lire.
    combo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    return *combo;
}

} // namespace velaryon::logic_pages::page_components::PageComponents
