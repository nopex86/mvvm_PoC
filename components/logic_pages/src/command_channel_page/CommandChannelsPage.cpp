#include "command_channel_page/CommandChannelsPage.hpp"

#include <QComboBox>
#include <QMessageBox>

#include "page_components/PageComponents.hpp"
#include "page_components/Row.hpp"
#include "page_components/SourceChannelOption.hpp"
#include "page_components/StateValueOption.hpp"

namespace velaryon::logic_pages::command_channel_page {

namespace PageComponents = page_components::PageComponents;
using page_components::Row;
using data_reader_interface::state_data_reader::CommandChannelParameters;

CommandChannelsPage::CommandChannelsPage(CommandChannelsPageViewModel& viewModel, QWidget* parent)
    : BasePageView(viewModel, parent)
    , m_viewModel(&viewModel)
{
    connect(this, &CommandChannelsPage::sourceChannelSelectionChanged, &viewModel,
            &CommandChannelsPageViewModel::setSourceChannel);
    connect(this, &CommandChannelsPage::commandedStateChangeRequested, &viewModel,
            &CommandChannelsPageViewModel::setCommandedState);
    // Différé : la reconstruction peut être demandée par une liste de la page.
    connect(&viewModel, &CommandChannelsPageViewModel::presentationChanged, this, &CommandChannelsPage::rebuild,
            Qt::QueuedConnection);
    connect(&viewModel, &CommandChannelsPageViewModel::errorOccurred, this,
            [this](const QString& message) { QMessageBox::warning(this, windowTitle(), message); });
    rebuild();
}

void CommandChannelsPage::rebuild()
{
    clearContent();
    if (m_viewModel.isNull()) {
        return;
    }
    for (const CommandChannelParameters& parameters : m_viewModel->commandParameters()) {
        const std::uint64_t commandChannelId = parameters.commandChannelId;

        // Ligne et widgets : possédés par leur parent Qt.
        auto* row = new Row(this);
        row->addWidget(PageComponents::makeLabel(QString::fromStdString(parameters.label),
                                                 PageComponents::LABEL_WIDTH, *row));

        QComboBox& sourceCombo = PageComponents::makeCombo(*row);
        page_components::fillSourceChannelCombo(sourceCombo, m_viewModel->sourceOptions(),
                                                parameters.sourceChannelId);
        row->addWidget(sourceCombo, PageComponents::EXPANDING_STRETCH);
        connect(&sourceCombo, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [this, &sourceCombo, commandChannelId](int index) {
                    emit sourceChannelSelectionChanged(commandChannelId, sourceCombo.itemData(index).toULongLong());
                });

        row->addWidget(PageComponents::makeLabel(tr("État commandé"), 0, *row));
        QComboBox& valueCombo = PageComponents::makeCombo(*row);
        page_components::fillStateValueCombo(valueCombo, m_viewModel->stateValueOptions(parameters.sourceChannelId),
                                             parameters.commandedStateValueId);
        row->addWidget(valueCombo, PageComponents::EXPANDING_STRETCH);
        connect(&valueCombo, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [this, &valueCombo, commandChannelId](int index) {
                    emit commandedStateChangeRequested(commandChannelId, valueCombo.itemData(index).toULongLong());
                });

        addContentWidget(*row);
    }
}

} // namespace velaryon::logic_pages::command_channel_page
