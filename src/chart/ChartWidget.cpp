#include "ChartWidget.h"

#include <QPaintEvent>
#include <QPainter>
#include <QVBoxLayout>
#include <iostream>

const static int STRETCH = 1;

ChartWidget::ChartWidget(const std::string& title, QWidget* parent)
    : QWidget(parent) {
  _mainLayout = new QVBoxLayout(this);
  _mainLayout->setContentsMargins(0, 2, 0, 0);

  _titlePanel = new QHBoxLayout();
  _titleLabel = new QLabel(title.c_str(), this);
  _titlePanel->addWidget(_titleLabel);
  _titlePanel->setAlignment(Qt::AlignCenter);

  _mainLayout->addLayout(_titlePanel);
}

void ChartWidget::setTitle(const std::string& title) const {
  _titleLabel->setText(title.c_str());
}

void ChartWidget::addPlot(PlotWidget* plot) {
  _plot = plot;
  _plot->setParent(this);
  auto* plotLayout = new QHBoxLayout();
  plotLayout->setContentsMargins(5, 0, 5, 0);
  plotLayout->addWidget(_plot, STRETCH);
  _mainLayout->addLayout(plotLayout, STRETCH);
}

void ChartWidget::addDataSeries(AxisType axis,
                                const std::vector<std::string>& labels,
                                const DataSeriesPtr& series) const {
  if (_plot != nullptr) {
    _plot->addDataSeries(axis, labels, series);
  }
}

void ChartWidget::addDataSeries(AxisType axis,
                                const DataSeriesPtr& series) const {
  if (_plot != nullptr) {
    _plot->addDataSeries(axis, series);
  }
}

void ChartWidget::showEvent(QShowEvent* event) {
  QPalette palette = this->palette();
  // palette.setColor(QPalette::Window, QColor(190, 0, 0));
  this->setPalette(palette);

  QWidget::showEvent(event);
}
