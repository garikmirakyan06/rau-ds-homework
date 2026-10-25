#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <cassert>

int timeRequiredToBuy(const std::vector<int>& tickets, int k) {
    if (tickets[k] == 0) {
        return 0;
    }
    std::queue<std::pair<int, int>> q;
    for (int i = 0; i < tickets.size(); i++) {
        if (tickets[i] > 0) {
            q.push({i, tickets[i]});
        }
    }
    int time = 0;
    while (!q.empty()) {
        std::pair<int, int> person = q.front();
        q.pop();
        time++;
        person.second--;
        if (person.first == k && person.second == 0) {
            return time;
        }
        if (person.second > 0) {
            q.push(person);
        }
    }
    return time;
}

void test_timeRequiredToBuy() {
    assert(timeRequiredToBuy({2, 3, 2}, 2) == 6);
    assert(timeRequiredToBuy({5, 1, 1, 1}, 0) == 8);

    assert(timeRequiredToBuy({3}, 0) == 3);

    std::cout << "timeRequiredToBuy passed" << std::endl;
}

int main() {
    test_timeRequiredToBuy();
    return 0;
}
