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
    if (_plot) {
        // swap into the current plot's slot so its layout and stretch are kept
        delete _mainLayout->replaceWidget(_plot, plot);
        delete _plot;
    } else {
        auto* plotLayout = new QHBoxLayout();
        plotLayout->setContentsMargins(5, 0, 5, 0);
        plotLayout->addWidget(plot, STRETCH);
        _mainLayout->addLayout(plotLayout, STRETCH);
    }
    _plot = plot;
}

void ChartWidget::clearPlot() {
    _titleLabel->clear();
    if (_plot) {
        _plot->clear();
    }
}

}  // namespace plg::kde
