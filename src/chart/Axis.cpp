#include "Axis.h"

#include "MathUtil.h"


// for highest tick, always leave some space at end of line
static constexpr double OFFSET_LINE_END = 10.0;


Axis::Axis(){
}

Axis::Axis(QLineF* line, const SeriesSummaryPtr& summary)
    : _line(line),
      _summary(summary){
}

Axis::Axis(Axis&& other) noexcept
    : _line(other._line), _summary(std::move(other._summary)){
    other._line = nullptr;
}

Axis& Axis::operator=(Axis&& other) noexcept{
    if (this != &other) {
        _line = other._line;
        _summary = std::move(other._summary);
        other._line = nullptr;
    }
    return *this;
}

int Axis::pixelsPerUnit() const{
    return static_cast<int>((_line->length() - OFFSET_LINE_END) / _summary->max);
}

/**
 * make last tick slight smaller that end of line
 * @return
 */
std::vector<int> Axis::ticks() const{
    std::vector<int> ticks;
    int f = static_cast<int>(_line->length() - OFFSET_LINE_END) / _ticks;
    for (int i = 1; i <= _ticks; ++i) {
        ticks.push_back(i * f);
    }
    return ticks;
}

void Axis::setLine(QLineF* line){
    _line = line;
}

void Axis::setSummary(const SeriesSummaryPtr& summary){
    _summary = summary;
}
