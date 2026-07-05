#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t)
{
    return;
}

std::vector<int> perm(int n)
{
	std::vector<int> ji(n), v1(n), v2(n), vv(n);
	std::priority_queue<int> pq;
	while (!pq.empty())
	{
		pq.pop();
	}
	int ll = 100000, rr = 100000, nw = 0;
	int kl = 0, rk = 0, rl = 0;
	for (int ii = 0; ii < n; ii++)
	{
		vv[ii] = -1, v1[ii] = 0, v2[ii] = 0, ji[ii] = 0;
	}
	for (int ii = 0; ii < n - 1; ii++)
	{
		nw = query(ii + 1, n - 1);
		if (nw < ll)
		{
			vv[ii] = nw;
			ll = nw;
		}
		if (ll == 0)
		{
			break;
		}
	}
	for (int ii = n - 1; ii > 0; ii--)
	{
		if (vv[ii] != -1)
		{
			if (rr > vv[ii])
			{
				rr = vv[ii];
			}
			continue;
		}
		if (rr == 0)
		{
			break;
		}
		nw = query(0, ii - 1);
		if (nw < rr)
		{
			vv[ii] = nw;
			rr = nw;
		}
		if (rr == 0)
		{
			break;
		}
	}
	for (int ii = 0; ii < n; ii++)
	{
		if (vv[ii] == 0)
		{
			kl = ii;
		}
		if (vv[ii] != n)
		{
			pq.push(vv[ii]);
			rk++;
		}
	}
	for (int ii = n - 1, j = 0, lll; ii >= 0 && j < rk; ii--)
	{
		lll = pq.top();
		if (ii > lll)
		{
			v1[rl] = ii;
			rl++;
		}
		else
		{
			pq.pop();
			j++;
		}
	}
	for (int i = 0; i < rl; i++)
	{
		v2[rl - i - 1] = v1[i];
	}
	ji[0] = -1, ji[kl] = -1;
	for (int ii = 1; ii < kl; ii++)
	{
		if (vv[ii] == -1 && vv[ii - 1] == -1)
		{
			ji[ii] = ji[ii - 1];
		}
		else if (vv[ii] == -1 && vv[ii - 1] != -1)
		{
			ji[ii] = vv[ii - 1];
		}
		else
		{
			ji[ii] = -1;
		}
	}
	ji[n - 1] = -1;
	for (int ii = n - 2; ii > kl; ii--)
	{
		if (vv[ii] == -1 && vv[ii + 1] == -1)
		{
			ji[ii] = ji[ii + 1];
		}
		else if (vv[ii] == -1 && vv[ii + 1] != -1)
		{
			ji[ii] = vv[ii + 1];
		}
		else
		{
			ji[ii] = -1;
		}
	}
	for (int ii = 0, j = n - 1; ii != kl || kl != j; )
	{
		while (ji[ii] == -1 && ii < kl)
		{
			ii++;
		}
		while (ji[j] == -1 && kl < j)
		{
			j--;
		}
		if (kl == ii && kl == j)
		{
			break;
		}
		if (ji[ii] > ji[j])
		{
			rl--;
			vv[ii] = v2[rl];
			ii++;
		}
		else if (ji[ii] < ji[j])
		{
			rl--;
			vv[j] = v2[rl];
			j--;
		}
	}
    return vv;
}
