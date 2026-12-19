#include "SpectrumItem.h"

#include <QSGGeometry>
#include <QSGGeometryNode>
#include <QSGVertexColorMaterial>
#include <algorithm>
#include <array>

namespace Kaleido {

SpectrumItem::SpectrumItem(QQuickItem* parent) : QQuickItem(parent)
{
    setFlag(ItemHasContents, true);
    setAntialiasing(false);
}

void SpectrumItem::setLowColor(const QColor& color)
{
    if (m_lowColor == color)
        return;
    m_lowColor = color;
    emit colorsChanged();
    update();
}

void SpectrumItem::setHighColor(const QColor& color)
{
    if (m_highColor == color)
        return;
    m_highColor = color;
    emit colorsChanged();
    update();
}

void SpectrumItem::setBarGap(qreal gap)
{
    const qreal bounded = std::clamp(gap, 0.0, 20.0);
    if (qFuzzyCompare(m_barGap, bounded))
        return;
    m_barGap = bounded;
    emit barGapChanged();
    update();
}

QSGNode* SpectrumItem::updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*)
{
    auto* node = static_cast<QSGGeometryNode*>(oldNode);
    constexpr int vertexCount = static_cast<int>(SpectrumBandCount) * 6;

    if (!node) {
        node = new QSGGeometryNode;
        auto* geometry = new QSGGeometry(QSGGeometry::defaultAttributes_ColoredPoint2D(),
                                         vertexCount);
        geometry->setDrawingMode(QSGGeometry::DrawTriangles);
        geometry->setVertexDataPattern(QSGGeometry::DynamicData);
        node->setGeometry(geometry);
        node->setFlag(QSGNode::OwnsGeometry, true);

        auto* material = new QSGVertexColorMaterial;
        node->setMaterial(material);
        node->setFlag(QSGNode::OwnsMaterial, true);
    }

    auto* geometry = node->geometry();
    auto* vertices = geometry->vertexDataAsColoredPoint2D();
    const qreal itemWidth = width();
    const qreal itemHeight = height();
    const qreal totalGap = m_barGap * static_cast<qreal>(SpectrumBandCount - 1);
    const qreal barWidth = std::max<qreal>(
        0.5, (itemWidth - totalGap) / static_cast<qreal>(SpectrumBandCount));

    const auto low = m_lowColor;
    const auto high = m_highColor;

    for (std::size_t i = 0; i < SpectrumBandCount; ++i) {
        const float level = m_frame ? std::clamp(m_frame->level(i), 0.0F, 1.0F) : 0.0F;
        const qreal x0 = static_cast<qreal>(i) * (barWidth + m_barGap);
        const qreal x1 = x0 + barWidth;
        const qreal y1 = itemHeight;
        const qreal y0 = itemHeight * (1.0 - static_cast<qreal>(level));

        const qreal t = static_cast<qreal>(i) /
                        static_cast<qreal>(SpectrumBandCount - 1);
        const QColor color(
            qRound(low.red() + (high.red() - low.red()) * t),
            qRound(low.green() + (high.green() - low.green()) * t),
            qRound(low.blue() + (high.blue() - low.blue()) * t));

        const auto r = static_cast<uchar>(color.red());
        const auto g = static_cast<uchar>(color.green());
        const auto b = static_cast<uchar>(color.blue());
        const auto a = static_cast<uchar>(color.alpha());

        const int base = static_cast<int>(i) * 6;
        vertices[base + 0].set(static_cast<float>(x0), static_cast<float>(y0), r, g, b, a);
        vertices[base + 1].set(static_cast<float>(x0), static_cast<float>(y1), r, g, b, a);
        vertices[base + 2].set(static_cast<float>(x1), static_cast<float>(y0), r, g, b, a);
        vertices[base + 3].set(static_cast<float>(x1), static_cast<float>(y0), r, g, b, a);
        vertices[base + 4].set(static_cast<float>(x0), static_cast<float>(y1), r, g, b, a);
        vertices[base + 5].set(static_cast<float>(x1), static_cast<float>(y1), r, g, b, a);
    }

    node->markDirty(QSGNode::DirtyGeometry);
    return node;
}

} // namespace Kaleido
