#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>

class TimeInterval {
public:
    int start;
    int end;

    TimeInterval(int start, int end) {
        this->start = start;
        this->end = end;
    }

    bool operator<(const TimeInterval& other) const {
        if (start != other.start) {
            return start < other.start;
        }
        return end < other.end;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(
    const std::vector<TimeInterval>& intervals) {

    std::set<TimeInterval> s;
    std::vector<TimeInterval> result;

    for (int i = 0; i < intervals.size(); ++i) {
        bool overlap = false;
        auto it = s.lower_bound(intervals[i]);

        if (it != s.end() && it->start < intervals[i].end) {
            overlap = true;
        }

        if (it != s.begin()) {
            auto prev = it;
            --prev;

            if (prev->end > intervals[i].start) {
                overlap = true;
            }
        }

        if (!overlap) {
            s.insert(intervals[i]);
        }
    }

    for (auto it = s.begin(); it != s.end(); ++it) {
        result.push_back(*it);
    }

    return result;
}

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(std::string category, double amount, int timestamp) {
        this->category = category;
        this->amount = amount;
        this->timestamp = timestamp;
    }

    bool operator<(const Transaction& other) const {
        if (category != other.category) {
            return category < other.category;
        }
        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> transactions;

public:
    void addTransaction(const Transaction& t) {
        transactions[t.category].insert(t);
    }

    double getTotalByCategory(const std::string& category) {
        if (transactions.count(category) == 0) {
            return 0.0;
        }

        double total = 0.0;
        auto& s = transactions[category];

        for (auto it = s.begin(); it != s.end(); ++it) {
            total += it->amount;
        }

        return total;
    }

    double getTotalByCategoryInTimeRange(
        const std::string& category, int start, int end) {

        if (transactions.count(category) == 0 || start > end) {
            return 0.0;
        }

        double total = 0.0;
        auto& s = transactions[category];

        auto left = s.lower_bound(Transaction(category, 0.0, start));
        auto right = s.upper_bound(Transaction(category, 0.0, end));

        while (left != right) {
            total += left->amount;
            ++left;
        }

        return total;
    }

    std::vector<std::string> getAllCategories() {
        std::vector<std::string> result;

        for (auto it = transactions.begin();
             it != transactions.end(); ++it) {
            result.push_back(it->first);
        }

        return result;
    }
};

int main() {
    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };

    auto merged = getNonOverlapingIntervals(intervals);

    for (int i = 0; i < merged.size(); ++i) {
        std::cout << "(" << merged[i].start << ", "
                  << merged[i].end << ")\n";
    }

    TransactionManager manager;

    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    std::cout << manager.getTotalByCategory("Food") << '\n';

    std::cout << manager.getTotalByCategoryInTimeRange(
        "Food", 1000, 1002) << '\n';

    auto categories = manager.getAllCategories();

    for (int i = 0; i < categories.size(); ++i) {
        std::cout << categories[i] << '\n';
    }

    return 0;
}