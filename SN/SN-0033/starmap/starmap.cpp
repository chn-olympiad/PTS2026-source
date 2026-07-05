// SN-0033 ZhangJiaNing XiAnJiaoTongDaXueFuShuZhongXue
#include "starmap.h"
const int N = 500;
int Deg[N + 9];
void init(int c, int t)
{
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
	for (int i = 1; i <= n; i++) Deg[i] = 0;
    int d = k - 1;
    int D = n - 1;
    int e = k * (k - 1) / 2;
    for (int i = 0; i < m; i++)
    	Deg[u[i]]++, Deg[v[i]]++;
    int tot = 0;
    for (int i = 1; i <= n; i++)
    	tot += (d % 2 ? D : Deg[i] + (D - Deg[i]) / 2 * 2);
    tot /= 2;
    if (e % 2 == 0 && (tot + m + e) % 2 != 0)
    	tot--;
    report(tot);
}
