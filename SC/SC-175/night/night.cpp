#include <bits/stdc++.h>
using namespace std;

const int N = 300;

int c, t, n, m, head, tail;
bool flaga;
int a[N], b[N], dq[1050], ans[N];

void dfs(int u)
{
	if (flaga) return;
	if (u == n - m + 1)
	{
		bool flag = 1;
		for (int i = head, j = 1; i <= tail && j <= m; i++, j++)
		{
			if (dq[i] != b[j])
			{
				flag = 0;
				break;
			}
		}
		if (flag)
		{
			flaga = 1;
			printf("Yes\n");
			for (int i = 1; i <= n - m; i++)
				printf("%d ", ans[i]);
			printf("\n");
		}
		return;
	}
	ans[u] = 1;
	int x = dq[head++], y = dq[head++];
	dq[++tail] = x ^ y;
	dfs(u + 1);
	if (flaga) return;
	tail--;
	dq[--head] = y, dq[--head] = x;
	x = dq[tail--], y = dq[tail--];
	dq[--head] = x ^ y;
	ans[u] = 2;
	dfs(u + 1);
	if (flaga) return;
	head++;
	dq[++tail] = y, dq[++tail] = x;
}

void solve()
{
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++)
		scanf("%d", &a[i]);
	for (int i = 1; i <= m; i++)
		scanf("%d", &b[i]);
	if (n <= 16)
	{
		head = 251, tail = 250;
		for (int i = 1; i <= n; i++)
			dq[++tail] = a[i];
		dfs(1);
		if (!flaga) printf("No\n");
		flaga = 0;
	}
	else if (m == 1)
	{
		int res = 0;
		for (int i = 1; i <= n; i++)
			res ^= a[i];
		if (res != b[1])
		{
			printf("No\n");
			return;
		}
		printf("Yes\n");
		for (int i = 1; i <= n - m; i++)
			printf("1 ");
		printf("\n");
	}
	else if (m == 2)
	{
		
	}
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &c, &t);
	while (t--) solve();
	return 0;
}
/*
checker:
#include <bits/stdc++.h>
using namespace std;

const int N = 500;

int n, m;
int a[N], b[N];

int main()
{
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
	for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
	deque<int> dq;
	for (int i = 1; i <= n; i++) dq.push_back(a[i]);
	for (int i = 1; i <= n - m; i++)
	{
		int op;
		scanf("%d", &op);
		if (op == 1)
		{
			int x = dq.front();
			dq.pop_front();
			int y = dq.front();
			dq.pop_front();
			dq.push_back(x ^ y);
		}
		else
		{
			int x = dq.back();
			dq.pop_back();
			int y = dq.back();
			dq.pop_back();
			dq.push_front(x ^ y);
		}
	}
	int now = 1;
	while (dq.size())
	{
//		cout << dq.front() << " ";
		if (dq.front() != b[now])
		{
			printf("WRONG ANSWER!\n");
			goto lol;
		}
		dq.pop_front(), now++;
	}
	printf("Accepted!\n");
	lol:
		while (dq.size()) cout << dq.front() << " ", dq.pop_front();
 	return 0;
}
*/