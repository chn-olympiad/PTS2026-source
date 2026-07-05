#include "perm.h"
using namespace std;
int nc;
void init(int c, int t) 
{
	nc = c;
    return;
}
std::vector<int> perm(int n) 
{
	int l = 0, r = n - 1;
	vector<int> vt, ans(n, 0);
	if (9 <= nc && nc <= 10)
	{
		int r = 0, nx = 1;
		while (r < n - 1)
		{
			++r;
			int x = query(l, r);
			if (x == nx)
				vt.push_back(r);
			else
			{
				ans[r] = nx;
				for (int i = nx + 1; i < x; i++)
					ans[vt.back()] = i, vt.pop_back();
				nx = x;
			}
		}
		return ans;
	}
	while (l < r)
	{
		int mid = (l + r) >> 1;
		int x = query(l, mid);
		if (x == 0)
			l = mid + 1;
		else
			r = mid;
	}
	bool flg = (l > n - 1 - r);
	int nx = 1, x = ((flg) ? query(0, r) : query(l, n - 1));
	while (l != 0 || r != n - 1)
	{
		int p;
		if ((x != nx) ^ flg)
		{
			++r;
			p = query(l, r);
			while (p == nx)
			{
				vt.push_back(r);
				++r;
				p = query(l, r);
			}
			ans[r] = nx;
			for (int i = nx + 1; i < p; i++)
			{
				ans[vt.back()] = i;
				vt.pop_back();
			}
			nx = p;
			if (flg)
				x = query(0, r);
		}
		else
		{
			--l;
			p = query(l, r);
			while (p == nx)
			{
				vt.push_back(l);
				--l;
				p = query(l, r);
			}
			ans[l] = nx;
			for (int i = nx + 1; i < p; i++)
			{
				ans[vt.back()] = i;
				vt.pop_back();
			}
			nx = p;
			if (!flg)
				x = query(l, n - 1);
		}
	}
    return ans;
}
