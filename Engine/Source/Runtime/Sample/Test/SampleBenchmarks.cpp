#include "Sample.hpp"

#include <benchmark/benchmark.h>

static void BenchmarkCalculateFibonacci(benchmark::State& State)
{
  const unsigned int Index = static_cast<unsigned int>(State.range(0));

  for (auto _ : State)
  {
    benchmark::DoNotOptimize(CalculateFibonacci(Index));
  }
}

BENCHMARK(BenchmarkCalculateFibonacci)->Arg(10)->Arg(50)->Arg(90);
