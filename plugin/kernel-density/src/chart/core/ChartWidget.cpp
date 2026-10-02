#include "ChartWidget.h"

#include <QPaintEvent>
#include <QPainter>
#include <QVBoxLayout>
#include <iostream>

namespace plg::kde {

const static int STRETCH = 1;

ChartWidget::ChartWidget(const QString& title, QWidget* parent) : QWidget(parent) {
    _mainLayout = new QVBoxLayout(this);
    _mainLayout->setContentsMargins(0, 2, 0, 0);

    _titlePanel = new QHBoxLayout();
    _titleLabel = new QLabel(title, this);
    _titlePanel->addWidget(_titleLabel);
    _titlePanel->setAlignment(Qt::AlignCenter);

    _mainLayout->addLayout(_titlePanel);
}

void ChartWidget::setTitle(const QString& title) {
    _titleLabel->setText(title);
}

void ChartWidget::addPlot(Plot* plot) {
    _plot = plot;
    _plot->setParent(this);
    auto* plotLayout = new QHBoxLayout();
    plotLayout->setContentsMargins(5, 0, 5, 0);
    plotLayout->addWidget(_plot, STRETCH);
    _mainLayout->addLayout(plotLayout, STRETCH);
}

void ChartWidget::clearPlot() const {
    _titleLabel->clear();
    if (_plot) {
        _plot->clear();
    }
}

}  // namespace plg::kde
