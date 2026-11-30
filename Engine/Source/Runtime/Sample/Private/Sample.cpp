#include "Sample.hpp"

unsigned long long CalculateFibonacci(const unsigned int Index)
{
  unsigned long long Previous = 0;
  unsigned long long Current = 1;

  for (unsigned int Step = 0; Step < Index; ++Step)
  {
    const unsigned long long Next = Previous + Current;
    Previous = Current;
    Current = Next;
  }

  return Previous;
}
