#include <bits/stdc++.h>
#include "perm.h"
#define int long long
using namespace std;

vector<signed> shrink(vector<int> &v)
{
	vector<signed> res;
	for (int &i : v)
		res.emplace_back(i);
	return res;
}

int C, T;

#undef int
void init(int c, int t)
#define int long long
{
	C = c, T = t;
}

const int N = 60010;
int mp[110][110], Pre[N], Suf[N];

#undef int
std::vector<int> perm(int n)
#define int long long
{
//	cout << "qqq\n";
	if (n <= 6)
	{
		int p[12], mp[15][15] = {0};
		iota(p + 1, p + n + 1, 0);
		for (int i = 1; i <= n; ++i)
			for (int j = i; j <= n; ++j)
				mp[i][j] = query(i - 1, j - 1);
		do
		{
			int ok = 1;
			for (int i = 1; i <= n; ++i)
				for (int j = i; j <= n; ++j)
				{
					int buc[15] = {0};
					for (int k = i; k <= j; ++k)
						++buc[p[k]];
					int mex = 0;
					while (buc[mex])
						++mex;
					if (mp[i][j] != mex)
					{
						ok = 0;
						goto label;
					}
				}
			label:;
			if (ok)
			{
				vector<int> res;
				for (int i = 1; i <= n; ++i)
					res.emplace_back(p[i]);
				return shrink(res);
			}
		} while (next_permutation(p + 1, p + n + 1));
		return vector<signed>{-1};
	}
	else
	{
//		cout << "000\n";
		vector<int> a(n, -1);
		memset(Pre, -1, sizeof Pre);
		memset(Suf, -1, sizeof Suf);
//		if (11 <= C && C <= 12)
//		{
//			int pos = -1;
//			for (int i = 0; i < n; ++i)
//			{
//				if (i == n - 1)
//				{
//					pos = i;
//					for (int j = i + 1; j < n; ++j)
//						Pre[j] = query(0, j - 1);
//					break;
//				}
//				Suf[i] = query(i + 1, n - 1);
//				if (!Suf[i])
//				{
//					pos = i;
//					for (int j = i + 1; j < n; ++j)
//						Pre[j] = query(0, j - 1);
//					break;
//				}
//			}
//			for (int i = 0; i < n; ++i)
//			{
//				swap(Pre[i], Suf[i]);
//				if (!~Pre[i])
//					Pre[i] = 0;
//				if (!~Suf[i])
//					Suf[i] = 0;
//			}
////			cout << "#Debug pos = " << pos << '\n';
////			cout << "#Debug Pre: ";
////			for (int i = 0; i < n; ++i)
////				cout << setw(2) << Pre[i] << ' ';
////			cout << '\n';
////			cout << "#Debug Suf: ";
////			for (int i = 0; i < n; ++i)
////				cout << setw(2) << Suf[i] << ' ';
////			cout << '\n';
//			assert(~pos);
//			a[pos] = 0;
//			if (!~a[0])
//				a[0] = Pre[0];
//			if (!~a[n - 1])
//				a[n - 1] = Suf[n - 1];
//			set<int> se;
//			for (int i = 0; i < n; ++i)
//				se.emplace(i);
//			for (int i = 0; i < n; ++i)
//				if (~a[i])
//					se.erase(a[i]);
//	//		cout << "#Debug pos = " << pos << ", n = " << n << '\n';
//			vector<pair<int, int>> v;
//			for (int i = 0; i < pos; ++i)
//				if (!~a[i])
//					v.emplace_back(Pre[i], i); // a[i] > pre[i]
//			for (int i = pos + 1; i < n; ++i)
//				if (!~a[i])
//					v.emplace_back(Suf[i], i); // a[i] > suf[i]
//			sort(v.begin(), v.end());
////			cout << "#Debug: Assert v.size() = " << v.size() << " and se.size() = " << se.size() << endl;
//			assert(v.size() == se.size());
//			for (auto &X : v)
//			{
//				int i = X.first, j = X.second;
//				a[j] = *se.begin();
//				se.erase(se.begin());
//			}
//	//		cout << "#Debug a: ";
//	//		for (int &i : a)
//	//			cout << i << ' ';
//	//		cout << '\n';
//			return shrink(a);
//		}
		int l = 0, r = n - 1, best = -1;
//		cout << "111\n";
		for (int i = 0; i < n; ++i)
		{
			if (i == n - 1)
			{
				best = i;
				for (int j = i + 1; j < n; ++j)
					Pre[j] = query(0, j - 1);
				break;
			}
			Suf[i] = query(i + 1, n - 1);
			if (!Suf[i])
			{
				best = i;
				for (int j = i + 1; j < n; ++j)
					Pre[j] = query(0, j - 1);
				break;
			}
		}
//		cout << "222\n";
		for (int i = 0; i < n; ++i)
		{
			swap(Pre[i], Suf[i]);
			if (!~Pre[i])
				Pre[i] = 0;
			if (!~Suf[i])
				Suf[i] = 0;
		}
//			while (l <= r)
//			{
//				int mid = l + r >> 1;
//	//			cout << "#Debug mid = " << mid << '\n';
//				int val = query(0, mid);
//				Suf[mid + 1] = val;
//				if (val)
//					best = mid, r = mid - 1;
//				else
//					l = mid + 1;
//			}
		const int pos = best;
		a[pos] = 0;
//		cout << "#Debug pos = " << pos << '\n';
		assert(~pos);
//		cout << "hyw?????\n";
		int pre = Suf[pos + 1], las = pos;
		// min(pos+1...n-1) = pre
		Suf[pos + 1] = pre;
//		cout << "333\n";
		for (int i = pos + 1; i < n - 1; ++i)
		{
			int now;
			if (!~Suf[i + 1])
				now = Suf[i + 1];
			else
				now = Suf[i + 1];
			Suf[i + 1] = now;
			// min(i+1...n-1) = now
			if (now != pre)
			{
				a[i] = pre;
				// [i+1,n-1] 段内必有值为 now 的元素 
				// 且 now 一定是最小值 
				// min(i+1...n-1) = now
				pre = now;
			}
		}
		pre = Pre[pos - 1], las = pos;
		// min(0...pos-1) = pre
		Pre[pos - 1] = pre;
//		cout << "444\n" ;
		for (int i = pos - 1; i; --i)
		{
			int now;
			now = Pre[i - 1];
//			now = query(i, n - 1);
			Pre[i - 1] = now;
			// min(0...i-1) = now
			if (now != pre)
			{
				a[i] = pre;
				pre = now;
			}
		}
//		cout << "test" << endl;
		if (!~a[0])
			a[0] = Pre[0];
		if (!~a[n - 1])
			a[n - 1] = Suf[n - 1];
//		cout << "555\n";
		set<int> se;
		for (int i = 0; i < n; ++i)
			se.emplace(i);
		for (int i = 0; i < n; ++i)
			if (~a[i])
				se.erase(a[i]);
//		cout << "666\n";
//		cout << "#Debug pos = " << pos << ", n = " << n << '\n';
		vector<pair<int, int>> v;
		for (int i = 0; i < pos; ++i)
			if (!~a[i])
				v.emplace_back(Pre[i], i); // a[i] > pre[i]
		for (int i = pos + 1; i < n; ++i)
			if (!~a[i])
				v.emplace_back(Suf[i], i); // a[i] > suf[i]
		sort(v.begin(), v.end());
		assert(v.size() == se.size());
//		cout << "777\n";
		for (auto &X : v)
		{
			int i = X.first, j = X.second;
			a[j] = *se.begin();
			se.erase(se.begin());
		}
//		cout << "#Debug a: ";
//		for (int &i : a)
//			cout << i << ' ';
//		cout << '\n';
//		vector<signed> ra = shrink(a);
//		cout << "888\n";
		return shrink(a);
	}
}

/*

0 1
6
3 5 1 4 2 0

*/ 

//  g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall -Wextra -lm -Wl,--stack=998244353
