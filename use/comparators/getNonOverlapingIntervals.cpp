#include <iostream>
#include <vector>
#include <set>
#include <stdexcept>
#include <cassert>

class TimeInterval {
public:
    int start;
    int end;

    TimeInterval(int start, int end) {
        if (start > end) {
            throw std::invalid_argument("start > end");
        }
        this->start = start;
        this->end = end;
    }

    bool operator<(const TimeInterval& other) const {
        return end <= other.start;
    }

    bool operator==(const TimeInterval& other) const {
        return start == other.start && end == other.end;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(const std::vector<TimeInterval>& intervals) {
    std::set<TimeInterval> s;
    for (const TimeInterval& interval : intervals) {
        s.insert(interval);
    }
    return std::vector<TimeInterval>(s.begin(), s.end());
}

void test_getNonOverlapingIntervals() {
    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };
    std::vector<TimeInterval> expected = {TimeInterval(60, 120), TimeInterval(200, 240)};
    assert(getNonOverlapingIntervals(intervals) == expected);

    std::vector<TimeInterval> nested = {TimeInterval(0, 100), TimeInterval(20, 30)};
    assert(getNonOverlapingIntervals(nested) == std::vector<TimeInterval>({TimeInterval(0, 100)}));

    std::cout << "getNonOverlapingIntervals passed" << std::endl;
}

int main() {
    test_getNonOverlapingIntervals();
    return 0;
}
