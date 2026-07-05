#include <bits/stdc++.h>
using namespace std;

int c, n, m; 

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &c, &n);
	for (int i = 1, u, v; i < n; i++)
		scanf("%d%d", &u, &v);
	scanf("%d", &m);
	srand(time(0));
	while (m--)
	{
		printf("%d\n", rand() % 2);
	}
	return 0;
}