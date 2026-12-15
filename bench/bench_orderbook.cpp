// Replays a synthetic order flow (adds around a moving mid, ~30% cancels)
// and reports throughput plus per-operation latency percentiles.

#include "falcon/OrderBook.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>

using namespace falcon;
using Clock = std::chrono::steady_clock;

int main(int argc, char** argv) {
    const std::size_t N = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 2'000'000;

    struct Op { bool isCancel; Order order; };
    std::vector<Op> ops;
    ops.reserve(N);

    std::mt19937_64 rng(42);
    std::uniform_int_distribution<int> offset(-50, 50), qty(1, 100), pct(0, 99);
    std::vector<OrderId> live;
    OrderId nextId = 1;
    for (std::size_t i = 0; i < N; ++i) {
        if (!live.empty() && pct(rng) < 30) {
            std::uniform_int_distribution<std::size_t> pick(0, live.size() - 1);
            std::size_t k = pick(rng);
            ops.push_back({true, {live[k], Side::Buy, 0, 0}});
            live[k] = live.back(); live.pop_back();
        } else {
            Side s = pct(rng) < 50 ? Side::Buy : Side::Sell;
            Price p = 100'000 + offset(rng);
            ops.push_back({false, {nextId, s, p, static_cast<Quantity>(qty(rng))}});
            live.push_back(nextId++);
        }
    }

    OrderBook book;
    std::vector<Trade> trades;
    trades.reserve(64);
    std::vector<std::uint32_t> lat;
    lat.reserve(N);
    std::size_t totalTrades = 0;

    const auto start = Clock::now();
    for (const Op& op : ops) {
        const auto t0 = Clock::now();
        if (op.isCancel) book.cancel(op.order.id);
        else             book.addLimit(op.order, trades);
        const auto t1 = Clock::now();
        lat.push_back(static_cast<std::uint32_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()));
        totalTrades += trades.size();
        trades.clear();
    }
    const double secs = std::chrono::duration<double>(Clock::now() - start).count();

    std::sort(lat.begin(), lat.end());
    auto pc = [&](double q) { return lat[static_cast<std::size_t>(q * (lat.size() - 1))]; };

    std::printf("ops           %zu\n", N);
    std::printf("trades        %zu\n", totalTrades);
    std::printf("throughput    %.2f M ops/s\n", N / secs / 1e6);
    std::printf("latency p50   %u ns\n", pc(0.50));
    std::printf("latency p99   %u ns\n", pc(0.99));
    std::printf("latency p99.9 %u ns\n", pc(0.999));
}
