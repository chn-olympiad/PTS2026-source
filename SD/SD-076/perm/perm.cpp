//25pts
#include "perm.h"
const int maxN1 = 105;
const int maxN2 = 3e4 + 5;

//public values
int p[maxN2];
bool used[maxN2];
std::vector<int> res, to_use;
//solution1 values
bool solve1, flag;
int mexs[maxN1][maxN1];
//solutionA values
bool solveA;
int mexs0[maxN2];

void init(int c, int t)
{
	if (c >= 1 && c <= 3) { solve1 = 1; }
	else if (c == 9 || c == 10) { solveA = 1; }
}
int getmex_of_p(int l, int r, int n)
{
	bool bucket[10] = {};
	for (int i = l; i <= r; i++) { bucket[p[i]] = 1; }
	for (int i = 0; i < n; i++)
	{
		if (!bucket[i]) { return i; }
	}
	return n;
}
void dfs(int x, int n)
{
	if (flag) { return; }
	if (x == n - 1)
	{
		for (int i = 0; i < n; i++)
		{
			for (int j = i; j < n; j++)
			{
				if (mexs[i][j] != getmex_of_p(i, j, n)) { return; }
			}
		}
		for (int i = 0; i < n; i++) { res.push_back(p[i]); }
		flag = 1;
		return;
	}
	for (int i = 0; i < to_use.size(); i++)
	{
		if (!used[to_use[i]])
		{
			used[to_use[i]] = 1;
			p[x] = to_use[i];
			dfs(x + 1, n);
			used[to_use[i]] = 0;
		}
	}
}
std::vector<int> solution1(int n)
{
	p[0] = query(1, n - 1);
	p[n - 1] = query(0, n - 2);
	used[p[0]] = used[p[n - 1]] = 1;
	for (int i = 0; i < n; i++)
	{
		if (!used[i]) { to_use.push_back(i); }
	}
	for (int i = 0; i < n; i++)
	{
		for (int j = i; j < n; j++)
		{
			mexs[i][j] = query(i, j);
		}
	}
	flag = 0;
	dfs(1, n);
	return res;
}
std::vector<int> solutionA(int n)
{
	for (int i = 0; i < n; i++) { mexs0[i] = query(0, i); }
	for (int i = 0; i < n - 1; i++)
	{
		if (mexs0[i] != mexs0[i + 1]) { p[i + 1] = mexs0[i]; }
		used[p[i + 1]] = 1;
	}
	for (int i = 0; i < n; i++)
	{
		if (!used[i]) { to_use.push_back(i); }
	}
	int cnt = 0;
	for (int i = 1; i < n - 1; i++)
	{
		if (!p[i]) { p[i] = to_use[cnt++]; }
	}
	for (int i = 0; i < n; i++) { res.push_back(p[i]); }
	return res;
}
std::vector<int> perm(int n)
{
	res.clear();
	to_use.clear();
	for (int i = 0; i < n; i++) { p[i] = 0; used[i] = 0; }
	if (solve1) { return solution1(n); }
	else { return solutionA(n); }
}
