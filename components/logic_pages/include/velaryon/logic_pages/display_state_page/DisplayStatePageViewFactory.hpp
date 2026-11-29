#pragma once

#include <QPointer>
#include <QString>
#include <QWidget>

#include "velaryon/core/result.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewFactory.hpp"

namespace velaryon::logic_pages::display_state_page {

/// @brief Fabrique de la vue de la page « Display State Ch » (pour un DisplayStatePageViewModel).
class DisplayStatePageViewFactory final : public velaryon::widget_logic_dialog::page_interface::IPageViewFactory {
public:
    bool isRelevantFor(const velaryon::widget_logic_dialog::page_interface::BasePageViewModel& page) const override;
    velaryon::core::Result<QPointer<velaryon::widget_logic_dialog::page_interface::BasePageView>, QString>
    createView(velaryon::widget_logic_dialog::page_interface::BasePageViewModel& page, QWidget* parent) const override;
};

} // namespace velaryon::logic_pages::display_state_page
