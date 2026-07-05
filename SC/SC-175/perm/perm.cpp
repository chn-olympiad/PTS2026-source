#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 3e4 + 5;

int flag;
int tmp[N], pos[N], res[15][15];
bool vis[N];

void init(int c, int t)
{
	if (c >= 1 && c <= 3) flag = 1; // n = 10
	else if (c >= 4 && c <= 8) flag = 2; // n = 100
	else if (c >= 9 && c <= 10) flag = 3; // A
	else if (c >= 11 && c <= 12) flag = 4; // B
	else if (c >= 13 && c <= 14) flag = 5; // C
	else if (c >= 15 && c <= 20) flag = 6; // 无限制 
	return;
}

int calc(vector<int> v, int n, int l, int r)
{
	vector<int> st(15);
	for (int i = l; i <= r; i++)
		st[v[i]] = 1;
	for (int i = 0; i < n; i++)
		if (!st[i]) return i;
	return n;
}

bool check(int n, vector<int> ans)
{
	for (int i = 0; i < n; i++)
		for (int j = i; j < n; j++)
			if (calc(ans, n, i, j) != res[i][j])
				return 0;
	return 1;
}

vector<int> perm(int n)
{
	if (flag == 1) // n = 10
	{
		for (int i = 0; i < n; i++)
			for (int j = i; j < n; j++)
				res[i][j] = query(i, j);
		vector<int> ans;
		ans.clear();
		for (int i = 0; i < n; i++)
			ans.push_back(i);
		do
		{
			if (check(n, ans)) break;
		} while (next_permutation(ans.begin(), ans.end()));
		return ans;
	}
	for (int i = 0; i < n; i++)
		tmp[i] = vis[i] = 0;
	if (flag == 4) // B 性质 
	{
		int p = 0;
		for (int i = 0; i < n; i++)
		{
			if (query(i, i) != 0)
			{
				tmp[i] = 0;
				p = i;
				break;
			}
		}
		for (int i = p; i > 0; i--)
			tmp[i - 1] = query(i, n - 1);
		for (int i = p; i <= n - 2; i++)
			tmp[i + 1] = query(0, i);
		vector<int> ans;
		ans.clear();
		for (int i = 0; i < n; i++)
			ans.push_back(tmp[i]);
		return ans;
	}
	else
	{
		for (int i = 0; i < n; i++)
		{
			if (query(i, i) != 0)
			{
				tmp[i] = 0, pos[0] = i;
				break;
			}
		}
		bool flag1 = 0;
		for (int i = pos[0]; i >= 0; i--)
		{
			if (query(i, pos[0]) > 1)
			{
				tmp[i] = 1, pos[1] = i;
				flag1 = 1;
				break;
			}
		}
		if (!flag1)
		{
			for (int i = pos[0] + 1; i < n; i++)
			{
				if (query(pos[0], i) > 1)
				{
					tmp[i] = 1, pos[1] = i;
					break;
				}
			}
		}
		// .....0.....1.....
		//   A     B     C
		int x = min(pos[0], pos[1]), y = max(pos[0], pos[1]);
		int num = query(x, y);
		if (num > 2) // 2 在 B 
		{
			// 可以得出：[2, num - 1] 都在 B 段，而 num 不在 B 段
			// 在 B 段中的数可以随意排列。重点是 A 和 C 段里的东西 
			int num2 = query(x, n - 1); // 这就包含了 B 和 C 段
			if (num != num2) // 说明 [num, num2 - 1] 都在 C	段，num2 在 A 段 
			{
				int lst = num2, lstp = x - 1;
				for (int i = x - 1; i >= 0; i--)
				{
					int now = query(i, n - 1);
					if (now != lst)
					{
						// i 这个位置是 lst + 1
						tmp[i] = lst + 1;
						// 这个区间中的部分数也确定了：[lst + 1, now - 1]
						for (int j = i + 1, k = lst + 1; k < now && j < lstp; j++, k++)
							tmp[j] = k;
						lst = now, lstp = i - 1;
					}
				}
			}
			else // 说明 C 中的每一个数都比 num 大，即 num 在 A 中 
			{
				int lst = num, lstp = x - 1;
				for (int i = x - 1; i >= 0; i--)
				{
					
					int now = query(i, n - 1);
					if (now != lst)
					{
						tmp[i] = lst;
						for (int j = i + 1, k = lst + 1; k < now && j < lstp; j++, k++)
							tmp[j] = k;
						lst = now, lstp = i - 1;
					}
				}
			}
		}
		else
		{
			int lst = num, lstp = x - 1;
			for (int i = x - 1; i >= 0; i--)
			{
				int now = query(i, n - 1);
				if (now != lst)
				{
					tmp[i] = lst + 1;
					for (int j = i + 1, k = lst + 1; k < now; j++, k++)
						tmp[j] = k;
					lst = now;
				}
			}
		}
		for (int i = 0; i < n; i++)
			vis[tmp[i]] = 1;
		for (int i = 0, j = 0; i < n; i++)
		{
			if (i == pos[0] || i == pos[1] || tmp[i] != 0) continue;
			while (j < n && vis[j]) j++;
			tmp[i] = j, vis[j] = 1;
		}
		vector<int> ans;
		ans.clear();
		for (int i = 0; i < n; i++)
			ans.push_back(tmp[i]);
		return ans;
	}
}