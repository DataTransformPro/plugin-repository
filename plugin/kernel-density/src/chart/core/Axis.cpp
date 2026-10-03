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
// finer step - also totalTicks()'s floor, so its FALLBACK_TICKS clamp is only
// ever a last resort rather than the normal path
static constexpr int MIN_NICE_TICKS = 3;

// tick count used when the computed count falls below MIN_NICE_TICKS (or is NaN)
static constexpr int FALLBACK_TICKS = 4;

// most ticks drawn on an axis
static constexpr int MAX_TICKS = 10;

Axis::Axis(const QLineF& line, const SeriesSummary& summary) : _line(line), _summary(summary) {
}

double Axis::baseline() const {
    assert(_summary.has_value() && "Axis must have a summary");
    if (_includeZeroBaseline) {
        return (std::min)(0.0, _summary->min);
    }
    return _summary->min;
}

double Axis::tickGap() const {
    assert(_summary.has_value() && "Axis must have a summary");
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
    if (!(ticks >= MIN_NICE_TICKS)) {
        return FALLBACK_TICKS;
    }
    if (ticks > MAX_TICKS) {
        return MAX_TICKS;
    }
    return static_cast<int>(ticks);
}

double Axis::pixelsPerUnit() const {
    if (!_summary) {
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
    for (double value : tickValues()) {
        ticks.push_back(static_cast<int>(std::round(toPixelOffset(value))));
    }
    return ticks;
}

size_t Axis::tickCount() const {
    return tickValues().size();
}

double Axis::toPixelOffset(double value) const {
    if (!_summary) {
        return 0.0;
    }
    return (value - baseline()) * pixelsPerUnit();
}

double Axis::firstTickOffset() const {
    double gap = tickGap();
    double base = baseline();
    // the epsilon stops a baseline that is already a multiple (give or take
    // floating-point noise) from being pushed up a whole step
    double offset = std::ceil(base / gap - 1e-9) * gap - base;
    // degenerate summaries (e.g. an empty series) can overflow here - keep the
    // run anchored at the baseline itself, as before
    if (!std::isfinite(offset) || offset < gap * 1e-9) {
        return 0.0;
    }
    return offset;
}

std::vector<double> Axis::tickValues() const {
    std::vector<double> values;
    if (!_summary) {
        return values;
    }
    double gap = tickGap();
    int total = totalTicks();
    double base = baseline();
    double offset = firstTickOffset();

    // ticks sit on multiples of gap within [baseline, baseline + total * gap].
    // A baseline that is itself a multiple gets a tick only when it isn't
    // pinned to zero; otherwise the first multiple above it is one step short
    // of the top, so the run has one fewer tick.
    int start = (offset == 0.0 && _includeZeroBaseline) ? 1 : 0;
    int last = offset == 0.0 ? total : total - 1;
    for (int i = start; i <= last; ++i) {
        values.push_back(base + offset + i * gap);
    }
    return values;
}

int Axis::tickDecimalPlaces() const {
    if (!_summary) {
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

void Axis::setSummary(const SeriesSummary& summary) {
    _summary = summary;
}

void Axis::setIncludeZeroBaseline(bool includeZeroBaseline) {
    _includeZeroBaseline = includeZeroBaseline;
}
}  // namespace plg::kde
