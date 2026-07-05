#include "starmap.h"
int nc;
void init(int c, int t) 
{
	nc = c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) 
{
	k = k * (k - 1) / 2;
	m = m % k;
	if (m == 0)
		m = k;
	report(n * (n - 1) / 2 + m - k);
}
/*
0 1 1 1 1 1 
1 0 0 0 1 1
1 1 0 0 1 1
1 1 1 0 1 1
1 1 1 1 0 1
1 1 1 1 1 0
 */
