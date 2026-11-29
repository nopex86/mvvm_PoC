// Tests de velaryon::core::ring_buffer::RingBuffer (sans Qt).

#include <cstdio>
#include <cstdlib>
#include <vector>

#include "velaryon/core/ring_buffer/RingBuffer.hpp"

namespace {

int failures = 0;

void check(bool condition, const char* expression, int line)
{
    if (!condition) {
        std::printf("ÉCHEC ligne %d : %s\n", line, expression);
        ++failures;
    }
}

#define CHECK(...) check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __LINE__)

} // namespace

int main()
{
    using velaryon::core::ring_buffer::RingBuffer;

    RingBuffer<int, 20> ring;
    CHECK(ring.empty());
    CHECK(RingBuffer<int, 20>::capacity() == 20);
    CHECK(ring.latest().is_err());
    CHECK(ring.at(0).is_err());

    for (int i = 1; i <= 5; ++i) {
        ring.push(i);
    }
    CHECK(ring.size() == 5);
    CHECK(ring.at(0).unwrap() == 1);
    CHECK(ring.latest().unwrap() == 5);

    // Dépassement de capacité : les plus anciens sont écrasés.
    for (int i = 6; i <= 25; ++i) {
        ring.push(i);
    }
    CHECK(ring.size() == 20);
    CHECK(ring.at(0).unwrap() == 6);
    CHECK(ring.at(19).unwrap() == 25);
    CHECK(ring.at(20).is_err());
    CHECK(ring.latest().unwrap() == 25);

    std::vector<int> visited;
    ring.forEach([&visited](int value) { visited.push_back(value); });
    CHECK(visited.size() == 20);
    CHECK(visited.front() == 6);
    CHECK(visited.back() == 25);
    for (std::size_t i = 1; i < visited.size(); ++i) {
        CHECK(visited[i] == visited[i - 1] + 1);
    }

    ring.clear();
    CHECK(ring.empty());
    CHECK(ring.latest().is_err());
    ring.push(42);
    CHECK(ring.latest().unwrap() == 42);

    if (failures == 0) {
        std::printf("ring_buffer_tests : OK\n");
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
