#include "ChartWidget.h"

#include <iostream>
#include <QPainter>
#include <QPaintEvent>
#include <QLabel>
#include <QVBoxLayout>

ChartWidget::ChartWidget(QWidget* parent) : QWidget(parent){
    _mainLayout = new QVBoxLayout(this);
    _mainLayout->setContentsMargins(0, 2, 0, 0);

    _titlePanel = new QHBoxLayout();
    QLabel* title = new QLabel("Chart Title", this);
    _titlePanel->addWidget(title);
    _titlePanel->setAlignment(Qt::AlignCenter);

    _mainLayout->addLayout(_titlePanel);
}

void ChartWidget::addPlot(PlotWidget* plot){
    _plot = plot;
    _plot->setParent(this);
    _mainLayout->addWidget(_plot, 1);
}

void ChartWidget::showEvent(QShowEvent* event){
    QPalette palette = this->palette();
    palette.setColor(QPalette::Window, QColor(190, 0, 0));
    this->setPalette(palette);

    QWidget::showEvent(event);
}

