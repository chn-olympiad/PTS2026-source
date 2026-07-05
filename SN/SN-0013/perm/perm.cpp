#include <bits/stdc++.h>

#include "perm.h"

using namespace std;

const int N = 3e4 + 7;

int C, a[N], res[N], pre[N], nxt[N];

vector <int> vec;

void init (int c, int t)
{
    C = c;
    return;
}

inline int q (int a, int b)
{
	return query (a - 1, b - 1);
}

std::vector <int> perm (int n)
{
    vec.clear ();
    if (C == 9 || C == 10)
    {
        int lst = 1;
        for (int i = 0; i < n; ++ i)
            a[i] = query (0, i);
        for (int i = 1; i < n; ++ i)
        {
            if (a[i] != a[i - 1])
            {
                res[i] = a[i - 1];
                for (int j = a[i - 1] + 1; j < a[i]; ++ j)
                {
                    while (res[lst] && lst <= n)
                        ++ lst;
                    res[lst ++ ] = j;
                }
            }
        }
        for (int i = 0; i < n; ++ i)
            vec.push_back (res[i]);
        return vec;
    }
    memset (nxt, 0, sizeof nxt);
    memset (pre, 0, sizeof pre);
	for (int i = 1; i <= n; ++ i)
		nxt[i] = i + 1;
	for (int i = 1; i <= n; ++ i)
		pre[i] = i - 1;
	int l = 1, r = n, p, x = 1;
	while (l <= r)
	{
		int mid = l + r >> 1;
		if (q (1, mid))
			r = mid - 1, p = mid;
		else
			l = mid + 1;
	}
	l = p, r = p, res[p] = 0;
	nxt[pre[p]] = nxt[p], pre[nxt[p]] = pre[p];
	while (l != 1 || r != n)
	{
		if (q (1, r) != x)
		{
			int ll = 1, rr = l - 1, d, y;
			while (ll <= rr)
			{
				int mid = ll + rr >> 1, yy = q (mid, r);
				if (yy != x)
					ll = mid + 1, d = mid, y = yy;
				else
					rr = mid - 1;
			}
            l = d;
			res[d] = x, nxt[pre[d]] = nxt[d], pre[nxt[d]] = pre[d], d = nxt[d], ++ x;
			while (x < y)
				res[d] = x, nxt[pre[d]] = nxt[d], pre[nxt[d]] = pre[d], d = nxt[d], ++ x;
		}
		else
		{
			int ll = r + 1, rr = n, d, y;
			while (ll <= rr)
			{
				int mid = ll + rr >> 1, yy = q (l, mid);
				if (yy != x)
					rr = mid - 1, d = mid, y = yy;
				else
					ll = mid + 1;
			}
            r = d;
			res[d] = x, nxt[pre[d]] = nxt[d], pre[nxt[d]] = pre[d], d = pre[d], ++ x;
			while (x < y)
				res[d] = x, nxt[pre[d]] = nxt[d], pre[nxt[d]] = pre[d], d = pre[d], ++ x;
		}
	}
    for (int i = 1; i <= n; ++ i)
        vec.push_back (res[i]);
	return vec;
}
