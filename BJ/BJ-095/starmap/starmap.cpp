#include "starmap.h"
#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
using namespace std;
constexpr int N{505};
int n;
void init(int c, int t)
{
    return;
}
namespace cone
{
	bitset<N> e[N];
	bool chk()
	{
		rep(i, 1, n) if(e[i].count() > 1)
		{
			int x = e[i]._Find_first(), y = e[i]._Find_next(x);
			e[i][x] = e[x][i] = e[i][y] = e[y][i] = 0;
			e[x][y] = e[y][x] = !e[x][y];//cout<<i<<' '<<x<<' '<<y<<endl;
			invert({i, x, y});
			return 1;
		}
        return 0;
	}
	void main(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
	{
        rep(i, 0, N - 1)
			e[i].reset();
		rep(i, 1, n) rep(j, 1, n)
			e[i][j] = i != j;
		rep(i, 0, m - 1)
			e[u[i]][v[i]] = e[v[i]][u[i]] = 0;
		int ans = 0;
		rep(i, 1, n)
			ans += n - 1 - (((n - 1) ^ (n - 1 - e[i].count())) & 1);
		report(ans >> 1);
		while(chk());
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    ::n = n;
    if(k == 3)
		return cone::main(n, m, k, p, u, v);
}
