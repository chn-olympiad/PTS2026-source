#include<iostream>
#include<deque>
using namespace std;

int c, T, n, m;
int a[100010];
int b[100010];
int op[100010], cnt;

bool dfs(deque<int> x)
{
//	printf("dfs: ");
//	for(int i = 0; i < x.size(); i++) printf("%d ", x[i]);
//	printf("\n");
	if(x.size() == m)
	{
		for(int i = 1; i <= m; i++) if(x[i - 1] != b[i]) return 0;
		return 1;
	}
	int x0 = x[0], x1 = x[1];
	x.pop_front();
	x.pop_front();
	x.push_back(x0 ^ x1);
	op[++cnt] = 1;
	if(dfs(x)) return 1;
	cnt--;
	x.pop_back(); 
	x.push_front(x1);
	x.push_front(x0);
	
	x0 = x.back(); 
	x.pop_back();
	x1 = x.back();
	x.pop_back();
	x.push_front(x0 ^ x1);
	op[++cnt] = 2;
	if(dfs(x)) return 1;
	cnt--;
	x.pop_front(); 
	x.push_back(x1);
	x.push_back(x0);
	return 0;
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &c, &T);
	while(T--)
	{
		scanf("%d%d", &n, &m);
		cnt = 0;
		int axor = 0, bxor = 0; 
		for(int i = 1; i <= n; i++) scanf("%d", &a[i]), axor ^= a[i];
		for(int i = 1; i <= m; i++) scanf("%d", &b[i]), bxor ^= b[i];
		if(axor != bxor)
		{
			printf("No\n");
			continue;
		}
		deque<int> x;
		for(int i = 1; i <= n; i++) x.push_back(a[i]);
		if(dfs(x))
		{
			printf("Yes\n");
			for(int i = 1; i <= cnt; i++) printf("%d ", op[i]);
			printf("\n");
		}
		else
		{
			printf("No\n");
		}
	}
	return 0;
}
