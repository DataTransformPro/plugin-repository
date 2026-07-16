#ifndef DTP_DATASERIES_H
#define DTP_DATASERIES_H
#include <stdexcept>
#include <vector>

/**
 * Series of values displayed in chart on a single axis
 */
template <typename T>
class DataSeries {
    std::vector<T> _values;

public:
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    DataSeries() = default;
    DataSeries(const std::vector<T>& values) : _values(values) {}
    ~DataSeries() = default;

    void setData(const std::vector<T>& values) {
        _values = values;
    }

    T& operator[](size_t index) {
        if (index >= _values.size()) {
            throw std::out_of_range("Index out of range");
        }
        return _values[index];
    }

    size_t size() const {
        return _values.size();
    }

    iterator begin() { return _values.begin(); }
    iterator end() { return _values.end(); }
    const_iterator begin() const { return _values.begin(); }
    const_iterator end() const { return _values.end(); }

    DataSeries(const DataSeries&) = delete;
    DataSeries(DataSeries&&) noexcept = default;
    DataSeries& operator=(const DataSeries&) = delete;
    DataSeries& operator=(DataSeries&&) noexcept = default;
};


#endif //DTP_DATASERIES_H
