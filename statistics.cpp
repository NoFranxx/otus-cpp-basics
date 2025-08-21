#include <iostream>
#include <limits>
#include <cmath>
#include <vector>
#include <algorithm>

class IStatistics {
public:
    virtual ~IStatistics() {}

    virtual void update(double next) = 0;
    virtual double eval() const = 0;
    virtual const char * name() const = 0;
};

class Min : public IStatistics {
public:
    Min() : m_min{std::numeric_limits<double>::min()} {}

    void update(double next) override {
        if (next < m_min) {
            m_min = next;
        }
    }

    double eval() const override {
        return m_min;
    }

    const char * name() const override {
        return "min";
    }

private:
    double m_min;
};

class Max : public IStatistics {
public:
    Max() : m_max{-std::numeric_limits<double>::max()} {}

    void update(double next) override {
        if (next > m_max) {
            m_max = next;
        }
    }

    double eval() const override {
        return m_max;
    }

    const char * name() const override {
        return "max";
    }

private:
    double m_max;
};

class Mean : public IStatistics {
public:
    Mean() : m_sum{0.0}, m_count{0} {}

    void update(double next) override {
        m_sum += next;
        m_count++;
    }

    double eval() const override {
        return (m_count > 0) ? (m_sum / m_count) : 0.0;
    }

    const char * name() const override {
        return "mean";
    }

private:
    double m_sum;
    size_t m_count;
};

class Std : public IStatistics {
public:
    Std() : m_sum{0.0}, m_sumSq{0.0}, m_count{0} {}

    void update(double next) override {
        m_sum += next;
        m_sumSq += next * next;
        m_count++;
    }

    double eval() const override {
        if (m_count < 2) return 0.0;
        double mean = m_sum / m_count;
        double variance = (m_sumSq / m_count) - (mean * mean);
        return std::sqrt(variance);
    }

    const char * name() const override {
        return "std";
    }

private:
    double m_sum;
    double m_sumSq;
    size_t m_count;
};

class Percentile : public IStatistics {
public:
    Percentile(int pct) : m_pct{pct} {}

    void update(double next) override {
        m_values.push_back(next);
    }

    double eval() const override {
        if (m_values.empty()) return 0.0;
        std::vector<double> sorted = m_values;
        std::sort(sorted.begin(), sorted.end());
        size_t idx = static_cast<size_t>(std::ceil((m_pct / 100.0) * sorted.size())) - 1;
        if (idx >= sorted.size()) idx = sorted.size() - 1;
        return sorted[idx];
    }

    const char * name() const override {
        return m_pct == 90 ? "pct90" : "pct95";
    }

private:
    int m_pct;
    std::vector<double> m_values;
};

int main() {
    const size_t statistics_count = 6;
    IStatistics *statistics[statistics_count];

    statistics[0] = new Min{};
    statistics[1] = new Max{};
    statistics[2] = new Mean{};
    statistics[3] = new Std{};
    statistics[4] = new Percentile{90};
    statistics[5] = new Percentile{95};

    double val = 0;
    while (std::cin >> val) {
        for (size_t i = 0; i < statistics_count; ++i) {
            statistics[i]->update(val);
        }
    }

    if (!std::cin.eof() && !std::cin.good()) {
        std::cerr << "Invalid input data\n";
        return 1;
    }

    for (size_t i = 0; i < statistics_count; ++i) {
        std::cout << statistics[i]->name() << " = " << statistics[i]->eval() << std::endl;
    }

    for (size_t i = 0; i < statistics_count; ++i) {
        delete statistics[i];
    }

    return 0;
}
