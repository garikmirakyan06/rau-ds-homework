#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stdexcept>
#include <cassert>

std::string hotPotato(const std::vector<std::string>& players, int k) {
    if (players.empty()) {
        throw std::invalid_argument("no players");
    }
    std::queue<std::string> q;
    for (int i = 0; i < players.size(); i++) {
        q.push(players[i]);
    }
    while (q.size() > 1) {
        for (int i = 0; i < k; i++) {
            q.push(q.front());
            q.pop();
        }
        q.pop();
    }
    return q.front();
}

void test_hotPotato() {
    assert(hotPotato({"ASD", "qwe", "zxc", ""}, 7) == "zxc");

    assert(hotPotato({"qwe"}, 3) == "qwe");

    std::cout << "hotPotato passed" << std::endl;
}

int main() {
    test_hotPotato();
    return 0;
}
