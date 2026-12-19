#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cassert>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(const std::string& category, double amount, int timestamp) {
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
    std::map<std::string, double> totals;

public:
    void addTransaction(const Transaction& t) {
        bool inserted = transactions[t.category].insert(t).second;
        if (inserted) {
            totals[t.category] += t.amount;
        }
    }

    double getTotalByCategory(const std::string& category) const {
        auto it = totals.find(category);
        if (it == totals.end()) {
            return 0.0;
        }
        return it->second;
    }

    double getTotalByCategoryInTimeRange(const std::string& category, int start, int end) const {
        auto it = transactions.find(category);
        if (it == transactions.end() || start > end) {
            return 0.0;
        }
        const std::set<Transaction>& s = it->second;
        auto first = s.lower_bound(Transaction(category, 0.0, start));
        auto last = s.upper_bound(Transaction(category, 0.0, end));
        double sum = 0.0;
        for (auto cur = first; cur != last; cur++) {
            sum += cur->amount;
        }
        return sum;
    }

    std::vector<std::string> getAllCategories() const {
        std::vector<std::string> categories;
        for (const auto& entry : transactions) {
            categories.push_back(entry.first);
        }
        return categories;
    }
};

void test_TransactionManager() {
    TransactionManager manager;
    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    assert(manager.getTotalByCategory("Food") == 105.0);

    assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) == 80.0);

    std::cout << "TransactionManager passed" << std::endl;
}

int main() {
    test_TransactionManager();
    return 0;
}
