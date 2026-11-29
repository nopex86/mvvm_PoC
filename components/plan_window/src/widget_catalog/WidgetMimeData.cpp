#include "widget_catalog/WidgetMimeData.hpp"

namespace velaryon::plan_window::widget_catalog::WidgetMimeData {

std::unique_ptr<QMimeData> encode(const QString& typeId)
{
    auto mimeData = std::make_unique<QMimeData>();
    mimeData->setData(QString::fromLatin1(MIME_TYPE), typeId.toUtf8());
    return mimeData;
}

bool canDecode(const QMimeData& mimeData)
{
    return mimeData.hasFormat(QString::fromLatin1(MIME_TYPE));
}

std::optional<QString> decode(const QMimeData& mimeData)
{
    if (!canDecode(mimeData)) {
        return std::nullopt;
    }
    const QString typeId = QString::fromUtf8(mimeData.data(QString::fromLatin1(MIME_TYPE)));
    if (typeId.isEmpty()) {
        return std::nullopt;
    }
    return typeId;
}

} // namespace velaryon::plan_window::widget_catalog::WidgetMimeData
