#include "perm.h"
#include <iostream>
const int N = 3e4 + 10;
using namespace std; 
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n, -1);
	int pos[N];
	for (int i = 0; i <= n; i++) pos[i] = -1;
	for (int i = 0; i < n; i++)
		if (query (i, i) != 0)
		{
			pos[0] = i;
			ans[i] = 0;
			break;
		}
//	cout << pos[0] << "\n";
	int mi = pos[0], mx = pos[0]; 
	for (int i = 1; i < n; i++)
	{
		bool f = 0;
//		cout << mi << " " << n - 1 << " " << query (mi, n - 1) << "\n";
		if (query (mi, n - 1) != i && mx < n - 1)
		{
//			cout << "RRRRR\n";
			for (int j = mx + 1; j < n; j++)
			{
				if (query (mi, j) != i)
				{
					pos[i] = j;
					ans[j] = i;
					break; 
				}
			}
			f = 1;
//			cout << i << " " << mi << " " << mx << pos[i] << "\n";
			if (pos[i] - mx == 2)
			{
				if (query (mi, pos[i]) != i + 1)
				{
//					cout << "B" << i + 1 << "\n";
					pos[i + 1] = pos[i] - 1;
					ans[pos[i] - 1]  = i + 1;
					mi = min (mi, pos[i]);
					mx = max (mx, pos[0]);
					i ++;
				}else
				{
					break;
				}
			}else if (pos[i] - mx > 2)
				break;
		}else
		{
//			cout <<"LLLLL\n";
			for (int j = mi - 1; j >= 0; j--)
			{
				if (query (j, mx) != i)
				{
					pos[i] = j;
					ans[j] = i;
					break; 
				}
			}
//			cout << mx << " " << mi << " " << pos[i] << "\n";
			if (mi - pos[i] == 2)
			{
				if (query (pos[i], mx) != i + 1)
				{
//					cout <<"B"<< i + 1 << "\n";
					pos[i + 1] = pos[i] + 1;
					ans[pos[i] + 1]  = i + 1;
					mi = min (mi, pos[i]);
					mx = max (mx, pos[0]);
					i ++;
				}else
				{
					break;
				}
			}else if (mi - pos[i] > 2)
				break;
		}
		mi = min (mi, pos[i]);
		mx = max (mx, pos[i]);
	}
	int mxnum = 0, now;
//	for (int i = n - 1; i >= 0; i--) cout << pos[i] << " ";
	for (int i = n - 1; i >= 0; i--)
	{
		if (pos[i] != -1) 
		{
			mxnum = i;
			break;
		}
	}
//	cout << "AA" << mxnum << " " << pos[mxnum] << "\n";
//	cout << mi << " " << mx << "\n";
	if (pos[mxnum] > mi) 
	{
		bool ok = 0;
		int notl = query (0, pos[mxnum]), notr = query (mi, n - 1);
		int need = query (mi, pos[mxnum]) - mxnum - 1, cur = mxnum;
		for (int i = mx + 1; i <= mx + need; i++) 
			ans[i] = (++cur != notl && cur != notr ? cur : ++cur), pos[cur] = i;
		if (mx + need < pos[mxnum])
		{
			++cur;
			for (int i = mi + need + 1; i < pos[mxnum]; i++)
				ans[i] = (++cur != notl && cur != notr ? cur : ++cur);
		}
		now = cur;
		need = query (mi, pos[mxnum]);
//		cout << notl << " " << notr << " " << need << "\n";
		int dlt = 1;
		if (mi - 1 >= 0) ans[mi - 1] = notr, mi--;
		if (pos[mxnum] + 1 < n) ans[pos[mxnum] + 1] = notl, dlt++;
		if (mi - 1 >= 0 && need != notl) ans[mi - 1] = need, mi--, ok = 1;
		for (int i = mi - 1; i >= 0; i--)
			ans[i] = (++cur != notl ? cur : ++cur);
		if (pos[mxnum] + dlt < n && !ok && need != notr && need != notl) ans[pos[mxnum] + dlt] = need, dlt++;
		for (int i = pos[mxnum] + dlt; i < n; i++)
			ans[i] = (++cur != notr ? cur : ++cur);
	}else if (pos[mxnum] < mx)
	{
		bool ok = 0;
		int need = query (pos[mxnum], mx) - 1 - mxnum, cur = mxnum;
		for (int i = mi - 1; i >= mi - need; i--) 
			ans[i] = ++cur, pos[cur] = i;
		if (mi - need > pos[mxnum])
		{
			++cur;
			for (int i = mi - need - 1; i > pos[mxnum]; i--)
				ans[i] = ++cur;
		}
		now = cur;
		if (mx + 1 < n) ans[mx + 1] = query (pos[mxnum], mx), mx++, ok = 1;
		for (int i = mx + 1; i < n; i++)
			ans[i] = ++cur;
		int dlt = 1;
		if (pos[mxnum] - 1 >= 0 && !ok) ans[pos[mxnum] - 1] = query (pos[mxnum], mx), dlt++;
		for (int i = pos[mxnum] - dlt; i >= 0; i--)
			ans[i] = ++cur;
	}
//	cout << now << "\n";
	return ans;
}
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

*/
