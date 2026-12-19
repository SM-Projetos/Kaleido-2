#pragma once

#include "../audio/SpectrumFrame.h"

#include <QQuickItem>

namespace Kaleido {

class SpectrumItem final : public QQuickItem {
    Q_OBJECT
    Q_PROPERTY(QColor lowColor READ lowColor WRITE setLowColor NOTIFY colorsChanged)
    Q_PROPERTY(QColor highColor READ highColor WRITE setHighColor NOTIFY colorsChanged)
    Q_PROPERTY(qreal barGap READ barGap WRITE setBarGap NOTIFY barGapChanged)

public:
    explicit SpectrumItem(QQuickItem* parent = nullptr);

    void setFrame(SpectrumFrame* frame) noexcept { m_frame = frame; }
    Q_INVOKABLE void requestUpdate() { update(); }

    QColor lowColor() const { return m_lowColor; }
    QColor highColor() const { return m_highColor; }
    qreal barGap() const noexcept { return m_barGap; }

    void setLowColor(const QColor& color);
    void setHighColor(const QColor& color);
    void setBarGap(qreal gap);

signals:
    void colorsChanged();
    void barGapChanged();

protected:
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) override;

private:
    SpectrumFrame* m_frame = nullptr;
    QColor m_lowColor{35, 190, 255};
    QColor m_highColor{170, 90, 255};
    qreal m_barGap = 3.0;
};

} // namespace Kaleido
