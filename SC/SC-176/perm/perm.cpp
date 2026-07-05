#include "perm.h"
#include <cstdio>
#include <algorithm>
#include <vector>
typedef long long ll;
const int N = 30005, kN = 15;
int test_case, T;
void init(int c, int t) {
	test_case = c, T = t;
}
int q[N], a[N], b[N], cnt[N];
int mp[kN][kN];
std::vector<int> perm(int n) {
	if (test_case <= 3) {
		int pos_0 = 0;
		for (int l = 0; l < n; l++) {
			for (int r = l; r < n; r++)
				mp[l][r] = query(l, r);
			if (mp[l][l] == 1)
				pos_0 = l;
		}
		for (int i = 0; i < n - 1; i++)
			a[i] = i + 1;
		while (1) {
			for (int i = 0; i < pos_0; i++)
				b[i] = a[i];
			b[pos_0] = 0;
			for (int i = pos_0 + 1; i < n; i++)
				b[i] = a[i - 1];
			bool ok = 1;
			for (int l = 0; l < n; l++) {
				int val = 0;
				for (int i = 0; i < n; i++)
					cnt[i] = 0; // Remember!
				for (int r = l; r < n; r++) {
					cnt[b[r]]++;
					while (cnt[val]) val++;
					if (val != mp[l][r]) {
						ok = 0;
						break;
					}
				}
				if (ok == 0)
					break;
			}
			if (ok) {
				std::vector<int> ret;
				for (int i = 0; i < n; i++)
					ret.push_back(b[i]);
				return ret;
			}
			if (!std::next_permutation(a, a + n - 1)) // notice
				break;
		}
		return {};
	} else {
		for (int l = 0; l < n; l++)
			a[l] = query(0, l), b[l] = q[l] = 0;
		b[0] = 0, q[0] = 1;
		for (int l = 1; l < n; l++)
			if (a[l] != a[l - 1]) {
				b[l] = a[l - 1], q[a[l - 1]] = 1;
			}
		int cnt = 0;
		for (int i = 1; i < n; i++)
			if (!b[i]) {
				while (q[cnt]) cnt++;
				b[i] = cnt, q[cnt] = 1;
			}
		std::vector<int> ret;
		for (int i = 0; i < n; i++)
			ret.push_back(b[i]);
		return ret;
	}
}
/*
LHSX - KaoShengMiHuoXingWeiDaShang:
Day2: @ 2026/3/8
- 8:33
Are you kidding me?
Two interactive problem.
Scare me to cry...
Test case 1-3 can ask the hole sequence.
Other stuff I don't know..
- 9:09
To be honest, I can't find a way to get perm
even though I know all of query.
But I can't just write dfs, that could not even pass 1-3.
- 9:41
I finally choose to write dfs. Well, maybe next_permutation.
that's (n-1)! n^2 T, 3e8, which is kinda dangerous,
but "time ./" it costs only 0.15s, magical.
+ 15pts.
No more samples, maybe we can try case 4-8?
Judge how's the situation now.
4-8 is attractive but maybe it's not that simple.
And some particial pts, maybe try p_0 = 0;
And T2, got literally no thoughts..
T3, I ever didn't figure out what it means now.
- 10:00
Ahhh, I spent time reading ugly T3,
Particial pts gives only 4 pts, you know what, leave it to the last.
Go T2, I think.
- 10:49
No way on T2, and no way on T3 now.
So dead.
I can't case 4-8, too, than the only thing I can do is p_0 = 0;
- 11:24
Oh, I thought I solved p_0 = 0;
- 11:52
Write a chker, I guess it's right now?
+ 10pts.
Ok I guess this is the end, again.
25 pts now, plus day, 80 in total, what a good number.

*/