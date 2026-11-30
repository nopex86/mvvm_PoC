#include "display_state_page/DisplayStatePage.hpp"

#include <QComboBox>
#include <QMessageBox>

#include "page_components/CollapsibleGroup.hpp"
#include "page_components/PageComponents.hpp"
#include "page_components/Row.hpp"
#include "page_components/SourceChannelOption.hpp"
#include "page_components/StateValueOption.hpp"

namespace velaryon::logic_pages::display_state_page {

namespace PageComponents = page_components::PageComponents;
using page_components::CollapsibleGroup;
using page_components::Row;
using page_components::StateValueOption;
using data_reader_interface::state_data_reader::DisplayStateChannelParameters;
using data_reader_interface::state_data_reader::DisplayStateValueParameters;

DisplayStatePage::DisplayStatePage(DisplayStatePageViewModel& viewModel, QWidget* parent)
    : BasePageView(viewModel, parent)
    , m_viewModel(&viewModel)
{
    connect(this, &DisplayStatePage::sourceChannelSelectionChanged, &viewModel,
            &DisplayStatePageViewModel::setSourceChannel);
    connect(this, &DisplayStatePage::displayStateValueChangeRequested, &viewModel,
            &DisplayStatePageViewModel::setDisplayStateValue);
    // Différé : la reconstruction peut être demandée par une liste de la page.
    connect(&viewModel, &DisplayStatePageViewModel::presentationChanged, this, &DisplayStatePage::rebuild,
            Qt::QueuedConnection);
    connect(&viewModel, &DisplayStatePageViewModel::errorOccurred, this,
            [this](const QString& message) { QMessageBox::warning(this, windowTitle(), message); });
    rebuild();
}

void DisplayStatePage::rebuild()
{
    clearContent();
    if (m_viewModel.isNull()) {
        return;
    }
    for (const DisplayStateChannelParameters& channel : m_viewModel->channelParameters()) {
        const std::uint64_t displayChannelId = channel.displayChannelId;

        // Groupe, lignes et widgets : possédés par leur parent Qt.
        auto* group = new CollapsibleGroup(this);
        group->addHeaderWidget(
            PageComponents::makeLabel(QString::fromStdString(channel.label), LABEL_WIDTH, *group));
        QComboBox& sourceCombo = PageComponents::makeCombo(*group);
        page_components::fillSourceChannelCombo(sourceCombo, m_viewModel->sourceOptions(), channel.sourceChannelId);
        group->addHeaderWidget(sourceCombo, PageComponents::EXPANDING_STRETCH);
        connect(&sourceCombo, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [this, &sourceCombo, displayChannelId](int index) {
                    emit sourceChannelSelectionChanged(displayChannelId, sourceCombo.itemData(index).toULongLong());
                });

        const std::vector<StateValueOption> options{m_viewModel->stateValueOptions(channel.sourceChannelId)};
        for (const DisplayStateValueParameters& value : m_viewModel->valueParameters(displayChannelId)) {
            const std::uint64_t displayStateValueId = value.displayStateValueId;
            auto* row = new Row(group);
            row->addWidget(PageComponents::makeLabel(QString::fromStdString(value.label), LABEL_WIDTH, *row));
            QComboBox& valueCombo = PageComponents::makeCombo(*row);
            page_components::fillStateValueCombo(valueCombo, options, value.stateValueId);
            row->addWidget(valueCombo, PageComponents::EXPANDING_STRETCH);
            connect(&valueCombo, qOverload<int>(&QComboBox::currentIndexChanged), this,
                    [this, &valueCombo, displayStateValueId](int index) {
                        emit displayStateValueChangeRequested(displayStateValueId,
                                                              valueCombo.itemData(index).toULongLong());
                    });
            // Aligne la liste sur celle de l'en-tête (qui précède le bouton ∨/∧).
            row->addSpacing(CollapsibleGroup::TOGGLE_WIDTH + PageComponents::ROW_SPACING);
            group->addRow(*row);
        }
        addContentWidget(*group);
    }
}

} // namespace velaryon::logic_pages::display_state_page
