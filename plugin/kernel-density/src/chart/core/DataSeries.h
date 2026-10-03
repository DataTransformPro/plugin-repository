#ifndef DTP_DATASERIES_H
#define DTP_DATASERIES_H
#include <algorithm>
#include <concepts>
#include <limits>
#include <stdexcept>
#include <vector>

#include "SeriesSummary.h"

namespace plg::kde {

/**
 * Non-template interface shared by all DataSeries<T> instantiations, so
 * heterogeneous series can be stored and owned via a single pointer type.
 */
class DataSeriesBase {
   public:
    virtual ~DataSeriesBase() = default;
    virtual size_t size() const = 0;

    virtual SeriesSummaryPtr summary() const = 0;

    virtual void clear() = 0;

    // value at index, widened to double regardless of the underlying series type
    virtual double valueAt(size_t index) const = 0;
};

using DataSeriesPtr = std::shared_ptr<DataSeriesBase>;

/**
 * Series of values displayed in chart on a single axis
 */
template <typename T>
    requires std::integral<T> || std::floating_point<T>

class DataSeries : public DataSeriesBase {
    std::vector<T> _values;

   public:
    using iterator = std::vector<T>::iterator;
    using const_iterator = std::vector<T>::const_iterator;

    DataSeries() = default;

    explicit DataSeries(std::vector<T> values) : _values(std::move(values)) {
    }

    ~DataSeries() override = default;

    void setData(std::vector<T> values) {
        _values = std::move(values);
    }

    T& operator[](size_t index) {
        if (index >= _values.size()) {
            throw std::out_of_range("Index out of range");
        }
        return _values[index];
    }

    size_t size() const override {
        return _values.size();
    }

    void clear() override {
        _values.clear();
    }

    void reserve(size_t capacity) {
        _values.reserve(capacity);
    }

    void add(T value) {
        _values.push_back(value);
    }

    double valueAt(size_t index) const override {
        if (index >= _values.size()) {
            throw std::out_of_range("Index out of range");
        }
        return static_cast<double>(_values[index]);
    }

    SeriesSummaryPtr summary() const override {
        SeriesSummaryPtr summary = std::make_shared<SeriesSummary>();
        summary->min = (std::numeric_limits<double>::max)();
        summary->max = std::numeric_limits<double>::lowest();
        summary->n = _values.size();
        for (const auto& value : _values) {
            summary->min = (std::min)(summary->min, static_cast<double>(value));
            summary->max = (std::max)(summary->max, static_cast<double>(value));
        }
        return summary;
    }

    iterator begin() {
        return _values.begin();
    }

    iterator end() {
        return _values.end();
    }

    const_iterator begin() const {
        return _values.begin();
    }

    const_iterator end() const {
        return _values.end();
    }

    DataSeries(const DataSeries&) = delete;
    DataSeries(DataSeries&&) noexcept = default;
    DataSeries& operator=(const DataSeries&) = delete;
    DataSeries& operator=(DataSeries&&) noexcept = default;
};

using DataSeriesDoublePtr = std::shared_ptr<DataSeries<double>>;
using DataSeriesIntPtr = std::shared_ptr<DataSeries<int>>;
}  // namespace plg::kde

#endif  // DTP_DATASERIES_H
