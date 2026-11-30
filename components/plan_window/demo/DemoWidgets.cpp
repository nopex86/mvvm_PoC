#include "DemoWidgets.hpp"

#include <algorithm>
#include <memory>

#include <QColor>
#include <QFont>
#include <QFrame>
#include <QObject>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QSize>
#include <QSizeF>
#include <QStringList>

#include "velaryon/logic_widget_interface/ILogicWidget.hpp"
#include "velaryon/plan_widget_interface/PlanWidgetFactory.hpp"
#include "velaryon/view_model_provider_interface/IViewModelProvider.hpp"

namespace velaryon::plan_window::demo {

namespace {

using velaryon::core::Result;
using velaryon::logic_widget_interface::ILogicWidget;
using velaryon::plan_widget_interface::PlanWidgetFactory;
using velaryon::view_model_provider_interface::IViewModelProvider;

/// View-Model d'afficheur factice dont la logique est paramétrable.
class DemoLogicViewModel final : public QObject, public ILogicWidget {
public:
    using QObject::QObject;
};

/// View-Model d'afficheur factice sans logique paramétrable.
class DemoPlainViewModel final : public QObject {
public:
    using QObject::QObject;
};

/**
 * Vue d'afficheur factice : rectangle titré, rendu identique aux widgets
 * génériques de la maquette (cadre 1,5 px, police proportionnelle).
 */
template <const char* Title, typename TViewModel>
class DemoFrameView final : public QFrame, public IViewModelProvider {
public:
    /// Constructeur d'aperçu : sans View-Model.
    explicit DemoFrameView(QWidget* parent)
        : QFrame(parent)
    {
    }

    DemoFrameView(TViewModel& viewModel, QWidget* parent)
        : QFrame(parent)
        , m_viewModel(&viewModel)
    {
    }

    QObject* viewModel() const override { return m_viewModel.data(); }

    QSize minimumSizeHint() const override { return QSize(40, 30); }

protected:
    void paintEvent(QPaintEvent*) override
    {
        const QColor blue(0x1a, 0x73, 0xe8);
        const QColor background(0xf7, 0xf6, 0xee);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        QPen pen(blue);
        pen.setWidthF(1.5);
        painter.setPen(pen);
        painter.setBrush(background);
        const QRectF frame = QRectF(rect()).adjusted(0.75, 0.75, -0.75, -0.75);
        painter.drawRect(frame);

        QFont font = painter.font();
        font.setPixelSize(std::max(8, static_cast<int>(std::min(width(), height()) * 0.22)));
        painter.setFont(font);
        painter.drawText(frame, Qt::AlignCenter, QString::fromUtf8(Title));
    }

private:
    QPointer<TViewModel> m_viewModel;
};

/// Fabrique d'un afficheur factice.
template <const char* Title, typename TViewModel>
class DemoFrameFactory final : public PlanWidgetFactory<DemoFrameView<Title, TViewModel>, TViewModel> {
public:
    explicit DemoFrameFactory(QSizeF defaultSize) : m_defaultSize(defaultSize) {}

    QString typeId() const override { return QStringLiteral("demo.") + QString::fromUtf8(Title); }
    QString displayName() const override { return QString::fromUtf8(Title); }
    QSizeF defaultSize() const override { return m_defaultSize; }

protected:
    Result<std::unique_ptr<TViewModel>, QString> createViewModel() override
    {
        return Result<std::unique_ptr<TViewModel>, QString>(velaryon::core::ok_tag, std::make_unique<TViewModel>());
    }

private:
    QSizeF m_defaultSize;
};

constexpr char kWidget1[] = "Widget 1";
constexpr char kWidget2[] = "Widget 2";
constexpr char kWidget3[] = "Widget 3";

} // namespace

Result<bool, QString>
registerDemoWidgets(velaryon::plan_widget_registry_interface::IPlanWidgetFactoryRegistrar& registrar)
{
    QStringList errors;
    using FactoryPointer = std::shared_ptr<plan_widget_interface::IPlanWidgetFactory>;
    for (FactoryPointer factory : std::initializer_list<FactoryPointer>{
             std::make_shared<DemoFrameFactory<kWidget1, DemoLogicViewModel>>(QSizeF(130, 80)),
             std::make_shared<DemoFrameFactory<kWidget2, DemoLogicViewModel>>(QSizeF(150, 90)),
             std::make_shared<DemoFrameFactory<kWidget3, DemoPlainViewModel>>(QSizeF(110, 70)),
         }) {
        Result<bool, QString> registered{registrar.registerFactory(std::move(factory))};
        if (registered.is_err()) {
            errors << registered.unwrap_err();
        }
    }
    if (!errors.isEmpty()) {
        return Result<bool, QString>(velaryon::core::err_tag, errors.join(QLatin1Char('\n')));
    }
    return Result<bool, QString>(velaryon::core::ok_tag, true);
}

} // namespace velaryon::plan_window::demo
