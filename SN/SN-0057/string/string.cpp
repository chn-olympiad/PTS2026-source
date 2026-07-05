//xianshitieyizhongxue wangzhengqinghe 13891989834 chusan
#include<bits/stdc++.h>
#define fir first
#define sec second
#define mkp make_pair
#define ll long long
#define inf 1000000010
#define infll 4000000000000000010ll
#define mod 998244353
#define maxn 5000
using namespace std;
int byx, aqx, n, k;
string s;
void init()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
}
void solve()
{
	cin >> n >> k >> s;
	for (int len = n;len <= 15;len++)
	{
		int ful = (1 << len) - 1;
		for (int sta = 0;sta <= ful;sta++)
		{
			string t;
			for (int i = 0;i < len;i++) t += (char)(((sta >> i) & 1) + '0');
			bool ck = 0;
			for (int i = 0;i + n - 1 < len;i++) if (s == t.substr(i, n)) ck = 1;
			if (!ck) continue;
			int tot = 0;
			for (int i = 0;i < len;i++) for (int j = 1;i + j - 1 < len;j++) if (s > t.substr(i, j)) tot++;
			if (tot == k) {cout << t << "\n"; return;}
		}
	}
	cout << "Impossible\n";
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	init();
	cin >> byx >> aqx;
	while (aqx--) solve();
	return 0;
}
