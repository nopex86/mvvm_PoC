#include "overlay/palette/WidgetPreview.hpp"

#include <memory>
#include <utility>

#include <QWidget>

namespace velaryon::plan_window::overlay::palette::WidgetPreview {

using velaryon::core::Result;

Result<QPixmap, QString> make(velaryon::plan_widget_interface::IPlanWidgetFactory& factory, int targetWidth)
{
    Result<std::unique_ptr<QWidget>, QString> created{factory.createPreviewView()};
    if (created.is_err()) {
        return Result<QPixmap, QString>(velaryon::core::err_tag, created.unwrap_err());
    }
    std::unique_ptr<QWidget> view = std::move(created).unwrap();
    if (!view) {
        return Result<QPixmap, QString>(velaryon::core::err_tag, QString());
    }
    view->setAttribute(Qt::WA_TranslucentBackground);
    view->resize(factory.defaultSize().toSize());
    QPixmap pixmap = view->grab();

    const double ratio = pixmap.devicePixelRatio();
    if (pixmap.width() / ratio > targetWidth) {
        pixmap = pixmap.scaledToWidth(static_cast<int>(targetWidth * ratio), Qt::SmoothTransformation);
        pixmap.setDevicePixelRatio(ratio);
    }
    return Result<QPixmap, QString>(velaryon::core::ok_tag, pixmap);
}

} // namespace velaryon::plan_window::overlay::palette::WidgetPreview
