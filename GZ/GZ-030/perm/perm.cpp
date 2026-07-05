// GZ-030 云城中学 幸进尧
#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t)
{
	
}

std::map <std::pair <int, int>, int> memory;
std::vector <int> pos, res;

int ask(int l, int r)
{
	if (memory.count({l, r}))
		return memory[{l, r}];
	return memory[{l, r}] = query(l, r);
}

std::vector <int> perm(int n)
{
	std::map <std::pair <int, int>, int> ().swap(memory);
	std::vector <int> ().swap(pos);
	std::vector <int> (n).swap(res);
	
	int l = 0, r = n - 1, zero = 0;
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (ask(0, mid)) r = (zero = mid) - 1;
		else l = mid + 1;
	}
	int v= 1; l = r = zero;
	while (l > 0 || r < n - 1)
		if (l == 0 || r < n - 1 && ask(0, r) == v)
		{
			while (r < n - 1)
			{
				pos.push_back(++r);
				if (ask(l, r) == v) continue;
				while (ask(l, r) > v) res[pos.back()] = v, pos.pop_back(), ++v;
				break;
			}
		}
		else
		{
			while (l > 0)
			{
				pos.push_back(--l);
				if (ask(l, r) == v) continue;
				while (ask(l, r) > v) res[pos.back()] = v, pos.pop_back(), ++v;
				break;
			}
		}
	
	return res;
}
