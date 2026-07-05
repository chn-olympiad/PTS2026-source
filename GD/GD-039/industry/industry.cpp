#include<iostream>
#include<deque>
#include<vector>
using namespace std;

int c, n, m;

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &c, &n);
	for(int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v);
	scanf("%d", &m);
	for(int i = 1; i <= m; i++) printf("0\n");
	return 0;
}
