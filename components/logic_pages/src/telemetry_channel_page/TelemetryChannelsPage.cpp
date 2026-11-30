#include "telemetry_channel_page/TelemetryChannelsPage.hpp"

#include <QComboBox>
#include <QMessageBox>
#include <QSpinBox>

#include "page_components/PageComponents.hpp"
#include "page_components/Row.hpp"
#include "page_components/SourceChannelOption.hpp"

namespace velaryon::logic_pages::telemetry_channel_page {

namespace PageComponents = page_components::PageComponents;
using page_components::Row;
using data_reader_interface::telemetry_data_reader::TelemetryChannelParameters;

namespace {

constexpr int kRoundingWidth = 100;

} // namespace

TelemetryChannelsPage::TelemetryChannelsPage(TelemetryChannelsPageViewModel& viewModel, QWidget* parent)
    : BasePageView(viewModel, parent)
    , m_viewModel(&viewModel)
{
    connect(this, &TelemetryChannelsPage::sourceChannelSelectionChanged, &viewModel,
            &TelemetryChannelsPageViewModel::setSourceChannel);
    connect(this, &TelemetryChannelsPage::roundingChangeRequested, &viewModel,
            &TelemetryChannelsPageViewModel::setRounding);
    connect(&viewModel, &TelemetryChannelsPageViewModel::errorOccurred, this,
            [this](const QString& message) { QMessageBox::warning(this, windowTitle(), message); });
    build();
}

void TelemetryChannelsPage::build()
{
    if (m_viewModel.isNull()) {
        return;
    }
    for (const TelemetryChannelParameters& parameters : m_viewModel->channelParameters()) {
        const std::uint64_t displayChannelId = parameters.displayChannelId;

        // Ligne et widgets : possédés par leur parent Qt.
        auto* row = new Row(this);
        row->addWidget(PageComponents::makeLabel(QString::fromStdString(parameters.label),
                                                 PageComponents::LABEL_WIDTH, *row));

        QComboBox& combo = PageComponents::makeCombo(*row);
        page_components::fillSourceChannelCombo(combo, m_viewModel->sourceOptions(), parameters.sourceChannelId);
        row->addWidget(combo, PageComponents::EXPANDING_STRETCH);
        connect(&combo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this, &combo, displayChannelId](int index) {
            emit sourceChannelSelectionChanged(displayChannelId, combo.itemData(index).toULongLong());
        });

        row->addWidget(PageComponents::makeLabel(tr("Arrondi :"), 0, *row));
        auto* rounding = new QSpinBox(row);
        rounding->setRange(0, MAX_ROUNDING);
        rounding->setFixedWidth(kRoundingWidth);
        rounding->setValue(parameters.rounding);
        row->addWidget(*rounding);
        connect(rounding, qOverload<int>(&QSpinBox::valueChanged), this, [this, displayChannelId](int value) {
            emit roundingChangeRequested(displayChannelId, static_cast<std::uint8_t>(value));
        });

        addContentWidget(*row);
    }
}

} // namespace velaryon::logic_pages::telemetry_channel_page
