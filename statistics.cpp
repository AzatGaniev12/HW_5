#include <iostream>
#include <limits>
#include <vector>

class IStatistics {


public:
	virtual ~IStatistics() {}

	virtual void update(double next) = 0;
	virtual double eval() const = 0;
	virtual const char * name() const = 0;
};

class Min : public IStatistics {
public:
	Min() : m_min{std::numeric_limits<double>::min()} {
	}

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
	Max() : m_max{std::numeric_limits<double>::max()} {
	}

	void update(double next) override {
		if (next < m_max) {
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

private:
    size_t count = 0;
    double mean = 0.0;

public:
    // Добавление нового значения в выборку
    void update(double newValue) {
        count++;
        double delta = newValue - mean;
        mean += delta / count;
    }

    size_t getCount() const {
        return count;
    }

    double getMean() const {
        if (count == 0) throw std::runtime_error("Выборка пуста");
        return mean;
	}
};



int main() {


	const size_t statistics_count = 1;
	IStatistics *statistics[statistics_count];

	statistics[0] = new Min{};
	statistics[0] = new Max{};
	statistics[0] = new Mean{};
	

	double val = 0;
	while (std::cin >> val) {
		for (size_t i = 0; i < statistics_count; ++i) {
			statistics[i]->update(val);
		}
	}

	// Handle invalid input data
	if (!std::cin.eof() && !std::cin.good()) {
		std::cerr << "Invalid input data\n";
		return 1;
	}

	// Print results if any
	for (size_t i = 0; i < statistics_count; ++i) {
		std::cout << statistics[i]->name() << " = " << statistics[i]->eval() << std::endl;
	}

	// Clear memory - delete all objects created by new
	for (size_t i = 0; i < statistics_count; ++i) {
		delete statistics[i];
	}

	return 0;
