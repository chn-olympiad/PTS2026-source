#include <cstdio>
#include <iostream>
using namespace std;
const int N = 1e5 + 5;

int idx, h[N];
struct edge{int to, nxt;}e[N << 1];
void addEdge(int u, int v)
{
	e[++idx] = (edge){v, h[u]};
	h[u] = idx;
}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);

	scanf("%d", &n);
	for(int i = 1, u, v;i < n;i++)scanf("%d%d", &u, &v), addEdge(u, v), addEdge(v, u);
	return 0;
}
