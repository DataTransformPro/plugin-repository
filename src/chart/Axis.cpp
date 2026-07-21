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
    double len = _line->length();
    // 0.9 factor - reduce pixels per unit a bit so as to make sure there is some space at top to cover largest value
    return static_cast<int>((len - OFFSET_LINE_END)/(_summary->max) * 0.9);
}

/**
 * make last tick slight smaller that end of line
 * @return
 */
std::vector<int> Axis::ticks(){
    std::vector<int> ticks;
    double power10 = dtp::roundUpToPowerOf10(_summary->max);
    double tickGap = power10 / 10;

    int totalTicks = std::ceil(_summary->max / tickGap);

    int ppu = pixelsPerUnit();
    for (int i = 1; i <= totalTicks; ++i) {
        ticks.push_back(i * tickGap * ppu);
    }
    _ticks = ticks.size();
    return ticks;
}

void Axis::setLine(QLineF* line){
    _line = line;
}

void Axis::setSummary(const SeriesSummaryPtr& summary){
    _summary = summary;
}
