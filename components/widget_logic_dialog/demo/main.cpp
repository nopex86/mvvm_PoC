/**
 * @file main.cpp
 * @brief Démo de widget_logic_dialog : le cadre de la fenêtre de logique seul.
 *
 * Deux pages factices (texte seul) montrent la navigation entre pages et les
 * boutons ; chaque page applique en écrivant une ligne dans le journal.
 * Les vraies pages sont dans la démo de logic_pages.
 */

#include <functional>
#include <memory>
#include <utility>

#include <QApplication>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "velaryon/core/result.hpp"
#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "velaryon/widget_logic_dialog/WidgetLogicDialogView.hpp"
#include "velaryon/widget_logic_dialog/WidgetLogicDialogViewModel.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageView.hpp"
#include "velaryon/widget_logic_dialog/page_interface/BasePageViewModel.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewFactory.hpp"
#include "velaryon/widget_logic_dialog/page_interface/IPageViewModelFactory.hpp"

namespace {

using velaryon::core::Result;
using velaryon::logic_widget_interface::ILogicWidget;
using velaryon::widget_logic_dialog::WidgetLogicDialogView;
using velaryon::widget_logic_dialog::WidgetLogicDialogViewModel;
using velaryon::widget_logic_dialog::page_interface::BasePageView;
using velaryon::widget_logic_dialog::page_interface::BasePageViewModel;
using velaryon::widget_logic_dialog::page_interface::IPageViewFactory;
using velaryon::widget_logic_dialog::page_interface::IPageViewModelFactory;

using Journal = std::function<void(const QString&)>;

/// Afficheur factice dont la logique est paramétrable.
class DemoLogicWidget final : public QObject, public ILogicWidget {
public:
    using QObject::QObject;
};

/// View-Model de page factice : un titre, un texte, apply() écrit dans le journal.
class DemoPageViewModel final : public BasePageViewModel {
public:
    DemoPageViewModel(QString title, QString text, Journal journal, QObject* parent)
        : BasePageViewModel(parent)
        , m_title(std::move(title))
        , m_text(std::move(text))
        , m_journal(std::move(journal))
    {
    }

    QString title() const override { return m_title; }
    QString text() const { return m_text; }

    Result<bool, QString> apply() override
    {
        m_journal(QStringLiteral("apply() : ") + m_title);
        return Result<bool, QString>(velaryon::core::ok_tag, true);
    }

private:
    QString m_title;
    QString m_text;
    Journal m_journal;
};

/// Vue de page factice : le texte du View-Model.
class DemoPageView final : public BasePageView {
public:
    DemoPageView(DemoPageViewModel& viewModel, QWidget* parent)
        : BasePageView(viewModel, parent)
    {
        auto* label = new QLabel(viewModel.text(), this);
        label->setWordWrap(true);
        addContentWidget(*label);
    }
};

class DemoPageViewModelFactory final : public IPageViewModelFactory {
public:
    DemoPageViewModelFactory(QString title, QString text, Journal journal)
        : m_title(std::move(title))
        , m_text(std::move(text))
        , m_journal(std::move(journal))
    {
    }

    bool isRelevantFor(const ILogicWidget&) const override { return true; }

    Result<QPointer<BasePageViewModel>, QString> createViewModel(ILogicWidget&, QObject* parent) const override
    {
        return Result<QPointer<BasePageViewModel>, QString>(
            velaryon::core::ok_tag, QPointer<BasePageViewModel>(new DemoPageViewModel(m_title, m_text, m_journal, parent)));
    }

private:
    QString m_title;
    QString m_text;
    Journal m_journal;
};

class DemoPageViewFactory final : public IPageViewFactory {
public:
    bool isRelevantFor(const BasePageViewModel& page) const override
    {
        return dynamic_cast<const DemoPageViewModel*>(&page) != nullptr;
    }

    Result<QPointer<BasePageView>, QString> createView(BasePageViewModel& page, QWidget* parent) const override
    {
        auto* demoPage = dynamic_cast<DemoPageViewModel*>(&page);
        if (demoPage == nullptr) {
            return Result<QPointer<BasePageView>, QString>(velaryon::core::err_tag,
                                                           QStringLiteral("Page inattendue."));
        }
        return Result<QPointer<BasePageView>, QString>(velaryon::core::ok_tag,
                                                       QPointer<BasePageView>(new DemoPageView(*demoPage, parent)));
    }
};

} // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle(QStringLiteral("Démo widget_logic_dialog"));
    auto* layout = new QVBoxLayout(&window);
    auto* open = new QPushButton(QStringLiteral("Ouvrir la fenêtre de logique"), &window);
    auto* journal = new QPlainTextEdit(&window);
    journal->setReadOnly(true);
    layout->addWidget(open);
    layout->addWidget(journal);

    const Journal log = [journal](const QString& line) { journal->appendPlainText(line); };
    DemoLogicWidget logicWidget;
    const WidgetLogicDialogViewModel::PageViewModelFactoryList viewModelFactories{
        std::make_shared<DemoPageViewModelFactory>(QStringLiteral("Page A"),
                                                   QStringLiteral("Première page factice."), log),
        std::make_shared<DemoPageViewModelFactory>(QStringLiteral("Page B"),
                                                   QStringLiteral("Seconde page factice."), log),
    };
    const WidgetLogicDialogView::PageViewFactoryList viewFactories{std::make_shared<DemoPageViewFactory>()};

    QObject::connect(open, &QPushButton::clicked, &window, [&]() {
        // Même schéma que PlanWindow : dialog non modal, propriétaire de son View-Model.
        auto viewModel = std::make_unique<WidgetLogicDialogViewModel>(logicWidget, viewModelFactories);
        auto* dialog = new WidgetLogicDialogView(*viewModel, viewFactories, &window);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        viewModel->setParent(dialog);
        static_cast<void>(viewModel.release());
        dialog->open();
    });

    window.resize(420, 300);
    window.show();
    return app.exec();
}
