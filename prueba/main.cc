#include <queue>
#include <vector>

template <typename T>
void ordena(std::queue<T> &c) {
    std::priority_queue<T, std::vector<T>, std::greater<T>> pq;

    // Inserim tots els elements de la cua en la cua de prioritat (O(n log n))
    while (!c.empty()) {
        pq.push(c.front());
        c.pop();
    }

    // Extraient els elements ordenats i reomplint la cua original (O(n log n))
    while (!pq.empty()) {
        c.push(pq.top());
        pq.pop();
    }
}

