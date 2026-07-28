#include "Axis.h"

#include <algorithm>

#include "MathUtil.h"

// for highest tick, always leave this many pixels of fixed space at the top of
// the line, regardless of the line's length - so it stays correct when the
// widget is resized
static constexpr double TOP_GAP = 10.0;

Axis::Axis() {}

Axis::Axis(QLineF* line, const SeriesSummaryPtr& summary) : _line(line), _summary(summary) {}

Axis::Axis(Axis&& other) noexcept : _line(other._line), _summary(std::move(other._summary)) { other._line = nullptr; }

Axis& Axis::operator=(Axis&& other) noexcept {
    if (this != &other) {
        _line = other._line;
        _summary = std::move(other._summary);
        other._line = nullptr;
    }
    return *this;
}

double Axis::baseline() const {
    assert(_summary != nullptr && "Axis must have a summary");
    return std::min(0.0, _summary->min);
}

double Axis::tickGap() const {
    assert(_summary != nullptr && "Axis must have a summary");
    return dtp::roundUpToPowerOf10(_summary->max - baseline()) / 10;
}

int Axis::totalTicks() const {
    int ticks = static_cast<int>(std::ceil((_summary->max - baseline()) / tickGap()));
    if (ticks < 3)
        ticks = 4;
    else if (ticks > 10)
        ticks = 10;
    return ticks;
}

double Axis::pixelsPerUnit() const {
    // scale so the highest tick (totalTicks() * tickGap()) lands exactly TOP_GAP
    // pixels below the top of the line, no matter how long the line currently is.
    // Kept as a double (not truncated) since ticks() multiplies this by values up
    // to totalTicks()*tickGap() - truncating here first would amplify the
    // rounding error by that same factor once tick pixel offsets are computed.
    double topTickValue = totalTicks() * tickGap();
    return (_line->length() - TOP_GAP) / topTickValue;
}

/**
 * make last tick slight smaller that end of line
 * @return
 */
std::vector<int> Axis::ticks() {
    std::vector<int> ticks;
    double gap = tickGap();
    int total = totalTicks();
    double ppu = pixelsPerUnit();

    for (int i = 1; i <= total; ++i) {
        ticks.push_back(static_cast<int>(std::round(i * gap * ppu)));
    }
    _ticks = ticks.size();
    return ticks;
}

double Axis::toPixelOffset(double value) const { return (value - baseline()) * pixelsPerUnit(); }

std::vector<double> Axis::tickValues() const {
    std::vector<double> values;
    double gap = tickGap();
    int total = totalTicks();
    double base = baseline();
    for (int i = 1; i <= total; ++i) {
        values.push_back(base + i * gap);
    }
    return values;
}

int Axis::tickDecimalPlaces() const {
    double gap = tickGap();
    int places = static_cast<int>(std::round(-std::log10(gap)));
    return std::max(0, places);
}

void Axis::setLine(QLineF* line) { _line = line; }

void Axis::setSummary(const SeriesSummaryPtr& summary) { _summary = summary; }
