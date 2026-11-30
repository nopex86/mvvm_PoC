#include "velaryon/widget_logic_dialog/WidgetLogicDialogViewModel.hpp"

#include <utility>

namespace velaryon::widget_logic_dialog {

using velaryon::core::Result;

WidgetLogicDialogViewModel::WidgetLogicDialogViewModel(QObject& logicWidget,
                                                       PageViewModelFactoryList pageFactoryList,
                                                       QObject* parent)
    : QObject(parent)
    , m_logicWidget(&logicWidget)
    , m_pageFactoryList(std::move(pageFactoryList))
{
}

bool WidgetLogicDialogViewModel::isEditable(const QObject& object)
{
    return dynamic_cast<const ILogicWidget*>(&object) != nullptr;
}

Result<QList<WidgetLogicDialogViewModel::BasePageViewModel*>, QString>
WidgetLogicDialogViewModel::pageViewModels()
{
    using PageList = QList<BasePageViewModel*>;

    if (m_logicWidget.isNull()) {
        return Result<PageList, QString>(velaryon::core::err_tag,
                                         tr("Le widget édité n'existe plus."));
    }

    if (!m_pagesBuilt) {
        // Conversion refaite à chaque appel : seul le QPointer garantit que
        // l'objet existe encore, aucun ILogicWidget* n'est conservé.
        auto* logicWidget = dynamic_cast<ILogicWidget*>(m_logicWidget.data());
        if (logicWidget == nullptr) {
            return Result<PageList, QString>(
                velaryon::core::err_tag, tr("Ce widget n'a pas de logique paramétrable."));
        }
        for (const std::shared_ptr<page_interface::IPageViewModelFactory>& factory : m_pageFactoryList) {
            if (!factory || !factory->isRelevantFor(*logicWidget)) {
                continue;
            }
            Result<QPointer<BasePageViewModel>, QString> created{factory->createViewModel(*logicWidget, this)};
            if (created.is_err()) {
                return Result<PageList, QString>(velaryon::core::err_tag, created.unwrap_err());
            }
            const QPointer<BasePageViewModel>& page = created.unwrap();
            if (page.isNull()) {
                return Result<PageList, QString>(
                    velaryon::core::err_tag, tr("Une fabrique de page a renvoyé un View-Model nul."));
            }
            m_pageViewModels.append(page);
        }
        m_pagesBuilt = true;
    }

    PageList pages;
    for (const QPointer<page_interface::BasePageViewModel>& page : m_pageViewModels) {
        if (!page.isNull()) {
            pages.append(page.data());
        }
    }
    return Result<PageList, QString>(velaryon::core::ok_tag, std::move(pages));
}

Result<bool, QString> WidgetLogicDialogViewModel::applyAll()
{
    Result<QList<BasePageViewModel*>, QString> pages{pageViewModels()};
    if (pages.is_err()) {
        return Result<bool, QString>(velaryon::core::err_tag, pages.unwrap_err());
    }
    for (BasePageViewModel* page : pages.unwrap()) {
        Result<bool, QString> applied{page->apply()};
        if (applied.is_err()) {
            return Result<bool, QString>(
                velaryon::core::err_tag,
                tr("Page « %1 » : %2").arg(page->title(), applied.unwrap_err()));
        }
    }
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::widget_logic_dialog
