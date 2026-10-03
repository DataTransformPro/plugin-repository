#include "ChartWidget.h"

#include <QVBoxLayout>
#include <stdexcept>

namespace plg::kde {

static constexpr int STRETCH = 1;

ChartWidget::ChartWidget(const QString& title, QWidget* parent) : QWidget(parent) {
    _mainLayout = new QVBoxLayout(this);
    _mainLayout->setContentsMargins(0, 2, 0, 0);

    auto* titlePanel = new QHBoxLayout();
    _titleLabel = new QLabel(title, this);
    titlePanel->addWidget(_titleLabel);
    titlePanel->setAlignment(Qt::AlignCenter);

    _mainLayout->addLayout(titlePanel);
}

void ChartWidget::setTitle(const QString& title) {
    _titleLabel->setText(title);
}

void ChartWidget::addPlot(Plot* plot) {
    if (plot == nullptr) {
        throw std::invalid_argument("ChartWidget: plot cannot be null");
    }
    if (plot == _plot) {
        return;
    }
    plot->setParent(this);
    if (!_plotLayout) {
        _plotLayout = new QHBoxLayout();
        _plotLayout->setContentsMargins(5, 0, 5, 0);
        _mainLayout->addLayout(_plotLayout, STRETCH);
    }
    // swap into the current plot's slot so its stretch is kept; the current plot may
    // already be gone from the layout (deleted, or moved away by a caller), so fall back to adding
    QLayoutItem* replaced = _plot ? _plotLayout->replaceWidget(_plot, plot) : nullptr;
    if (replaced) {
        delete replaced;
    } else {
        _plotLayout->addWidget(plot, STRETCH);
    }
    delete _plot;
    _plot = plot;
}

void ChartWidget::clearPlot() {
    _titleLabel->clear();
    if (_plot) {
        _plot->clear();
    }
}

}  // namespace plg::kde
