#include "Axis.h"

#include <algorithm>
#include <cmath>
#include <cassert>

#include "MathUtil.h"

namespace plg::kde {

// for highest tick, always leave this many pixels of fixed space at the top of
// the line, regardless of the line's length - so it stays correct when the
// widget is resized
static constexpr double TOP_GAP = 10.0;

// fewest gridlines a chosen tick step should produce before falling back to a
// finer step - matches totalTicks()'s own "raise to 4 if below this" floor,
// so that clamp is only ever a last resort rather than the normal path
static constexpr int MIN_NICE_TICKS = 3;

Axis::Axis(const QLineF& line, const SeriesSummaryPtr& summary) : _line(line), _summary(summary) {
}

double Axis::baseline() const {
    assert(_summary != nullptr && "Axis must have a summary");
    if (_includeZeroBaseline) {
        return (std::min)(0.0, _summary->min);
    }
    return _summary->min;
}

double Axis::tickGap() const {
    assert(_summary != nullptr && "Axis must have a summary");
    double span = _summary->max - baseline();
    double magnitude = plg::kde::roundUpToPowerOf10(span) / 10;

    // prefer the coarsest "nice" step (a decade, or half/a fifth/a tenth of
    // one) that still produces at least MIN_NICE_TICKS gridlines. Without
    // this, a span that just clears a decade boundary (e.g. max == 10, whose
    // decade-based gap is already 10) collapses to a single raw tick and gets
    // padded out to 4x its actual size by totalTicks()'s minimum-tick clamp.
    for (double candidate : {magnitude, magnitude / 2, magnitude / 5, magnitude / 10}) {
        if (std::ceil(span / candidate) >= MIN_NICE_TICKS) {
            return candidate;
        }
    }
    return magnitude / 10;
}

int Axis::totalTicks() const {
    double ticks = std::ceil((_summary->max - baseline()) / tickGap());
    if (!(ticks >= 3))
        return 4;
    if (ticks > 10)
        return 10;
    return static_cast<int>(ticks);
}

double Axis::pixelsPerUnit() const {
    if (_summary == nullptr) {
        return 0.0;
    }

    // scale so the highest tick (totalTicks() * tickGap()) lands exactly TOP_GAP
    // pixels below the top of the line, no matter how long the line currently is.
    // Kept as a double (not truncated) since ticks() multiplies this by values up
    // to totalTicks()*tickGap() - truncating here first would amplify the
    // rounding error by that same factor once tick pixel offsets are computed.
    double topTickValue = totalTicks() * tickGap();
    return (_line.length() - TOP_GAP) / topTickValue;
}

/**
 * make last tick slightly before end of the axis line
 * @return pixel offset of each tick along the axis line, from its start
 */
std::vector<int> Axis::ticks() const {
    std::vector<int> ticks;
    if (_summary == nullptr) {
        return ticks;
    }
    double gap = tickGap();
    int total = totalTicks();
    double ppu = pixelsPerUnit();

    // when the baseline isn't pinned to zero, it's the series' own minimum,
    // so label it too by starting the tick run at the axis line's pixel 0
    int start = _includeZeroBaseline ? 1 : 0;
    for (int i = start; i <= total; ++i) {
        ticks.push_back(static_cast<int>(std::round(i * gap * ppu)));
    }
    return ticks;
}

size_t Axis::tickCount() const {
    if (_summary == nullptr) {
        return 0;
    }
    // same range ticks() iterates: [start, totalTicks()]
    int start = _includeZeroBaseline ? 1 : 0;
    return static_cast<size_t>(totalTicks() - start + 1);
}

double Axis::toPixelOffset(double value) const {
    if (_summary == nullptr) {
        return 0.0;
    }
    return (value - baseline()) * pixelsPerUnit();
}

std::vector<double> Axis::tickValues() const {
    std::vector<double> values;
    if (_summary == nullptr) {
        return values;
    }
    double gap = tickGap();
    int total = totalTicks();
    double base = baseline();
    int start = _includeZeroBaseline ? 1 : 0;
    for (int i = start; i <= total; ++i) {
        values.push_back(base + i * gap);
    }
    return values;
}

int Axis::tickDecimalPlaces() const {
    if (_summary == nullptr) {
        return 0;
    }
    double gap = tickGap();
    // ceil, not round, so half/fifth steps (like 0.5, 0.05, 0.2) get enough places;
    // the epsilon stops an exact decade (0.1) from rounding up an extra place
    int places = static_cast<int>(std::ceil(-std::log10(gap) - 1e-9));
    return (std::max)(0, places);
}

void Axis::setLine(const QLineF& line) {
    _line = line;
}

void Axis::setSummary(const SeriesSummaryPtr& summary) {
    _summary = summary;
}

void Axis::setIncludeZeroBaseline(bool includeZeroBaseline) {
    _includeZeroBaseline = includeZeroBaseline;
}
}  // namespace plg::kde
