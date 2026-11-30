#include "state_channel_page/StateChannelsPage.hpp"

#include <QColor>
#include <QColorDialog>
#include <QComboBox>
#include <QMessageBox>
#include <QPushButton>

#include "page_components/CollapsibleGroup.hpp"
#include "page_components/PageComponents.hpp"
#include "page_components/Row.hpp"
#include "page_components/SourceChannelOption.hpp"

namespace velaryon::logic_pages::state_channel_page {

namespace PageComponents = page_components::PageComponents;
using page_components::CollapsibleGroup;
using page_components::Row;
using data_reader_interface::state_data_reader::StateChannelParameters;

namespace {

/// Bouton de couleur : fond de la couleur choisie, texte lisible dessus.
void applyColorStyle(QPushButton& button, const QString& color)
{
    button.setText(color);
    const QString text = QColor(color).lightnessF() > 0.6 ? QStringLiteral("#1a73e8") : QStringLiteral("#f7f6ee");
    button.setStyleSheet(QStringLiteral("QPushButton { background: %1; color: %2; }").arg(color, text));
}

} // namespace

StateChannelsPage::StateChannelsPage(StateChannelsPageViewModel& viewModel, QWidget* parent)
    : BasePageView(viewModel, parent)
    , m_viewModel(&viewModel)
{
    connect(this, &StateChannelsPage::sourceChannelSelectionChanged, &viewModel,
            &StateChannelsPageViewModel::setSourceChannel);
    connect(this, &StateChannelsPage::stateValueColorChangeRequested, &viewModel,
            &StateChannelsPageViewModel::setStateValueColor);
    // Différé : la reconstruction peut être demandée par une liste de la page.
    connect(&viewModel, &StateChannelsPageViewModel::presentationChanged, this, &StateChannelsPage::rebuild,
            Qt::QueuedConnection);
    connect(&viewModel, &StateChannelsPageViewModel::errorOccurred, this,
            [this](const QString& message) { QMessageBox::warning(this, windowTitle(), message); });
    rebuild();
}

void StateChannelsPage::rebuild()
{
    clearContent();
    if (m_viewModel.isNull()) {
        return;
    }
    for (const StateChannelParameters& parameters : m_viewModel->channelParameters()) {
        const std::uint64_t displayChannelId = parameters.displayChannelId;

        // Groupe, lignes et widgets : possédés par leur parent Qt.
        auto* group = new CollapsibleGroup(this);
        group->addHeaderWidget(PageComponents::makeLabel(QString::fromStdString(parameters.label),
                                                         PageComponents::LABEL_WIDTH, *group));
        QComboBox& combo = PageComponents::makeCombo(*group);
        page_components::fillSourceChannelCombo(combo, m_viewModel->sourceOptions(), parameters.sourceChannelId);
        group->addHeaderWidget(combo, PageComponents::EXPANDING_STRETCH);
        connect(&combo, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [this, &combo, displayChannelId](int index) {
                    emit sourceChannelSelectionChanged(displayChannelId, combo.itemData(index).toULongLong());
                });

        for (const StateValueRow& valueRow : m_viewModel->stateValueRows(displayChannelId)) {
            auto* row = new Row(group);
            row->addWidget(PageComponents::makeLabel(valueRow.label, PageComponents::LABEL_WIDTH, *row));
            auto* colorButton = new QPushButton(row);
            colorButton->setMinimumWidth(PageComponents::COMBO_WIDTH);
            colorButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            applyColorStyle(*colorButton, valueRow.color);
            const std::uint64_t stateValueId = valueRow.stateValueId;
            const QString label = valueRow.label;
            connect(colorButton, &QPushButton::clicked, this,
                    [this, colorButton, stateValueId, label] { chooseColor(*colorButton, stateValueId, label); });
            row->addWidget(*colorButton, PageComponents::EXPANDING_STRETCH);
            // Aligne le bouton sur la liste de l'en-tête (qui précède le bouton ∨/∧).
            row->addSpacing(CollapsibleGroup::TOGGLE_WIDTH + PageComponents::ROW_SPACING);
            group->addRow(*row);
        }
        addContentWidget(*group);
    }
}

void StateChannelsPage::chooseColor(QPushButton& button, std::uint64_t stateValueId, const QString& label)
{
    const QColor chosen = QColorDialog::getColor(QColor(button.text()), this, tr("Couleur de « %1 »").arg(label));
    if (!chosen.isValid()) {
        return;  // annulé
    }
    const QString color = chosen.name();
    applyColorStyle(button, color);
    emit stateValueColorChangeRequested(stateValueId, color);
}

} // namespace velaryon::logic_pages::state_channel_page
