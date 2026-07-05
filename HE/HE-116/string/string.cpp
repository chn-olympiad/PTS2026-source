#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int N = 300;
string s, ans;
int c, t, n, k, nxt[N], cnt[N][N], ans2 = 1;
void KMP()
{
	for(int i = 1;i < s.size();i ++) nxt[i] = 0;
	for(int i = 2, j = 0;i < s.size();i ++)
	{
		while(j && s[j + 1] != s[i]) j = nxt[j];
		if(s[j + 1] == s[i]) j ++;
		nxt[i] = j;
	 } 
}
void dfs(int limit, string p, int st)
{
	if(st < limit)
	{
		dfs(limit, p + '0', st + 1);
		dfs(limit, p + '1', st + 1);	
	}
	else
	{
		bool f = 0;
		for(int i = 0;i <= p.size() - n;i ++)
		{
			int nowi = 0, nowj = i;
			while(nowi < n && ans[nowi] == p[nowj]) nowi ++, nowj ++;
			f = nowi == n ? 1 : f;
		}
		if(!f) return ;
		int su = 0;
		for(int i = 0;i < p.size();i ++)
			for(int j = i;j < p.size();j ++)
				if(p.substr(i, j - i + 1) < ans) su ++;
		if(su == k) ans = p, ans2 = 0;
		return ;	
	}
}
int main()
{
	ios::sync_with_stdio(false);cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin);freopen("string.out", "w", stdout);
	cin >> c >> t;
	while(t --)
	{
		cin >> n >> k;
		cin >> s;ans = s;s = ' ' + s;
		if(n <= 15 && k <= 200)
		{
			for(int i = n;i <= 15;i ++)
			{
				dfs(i, "", 0);
				if(!ans2){cout << ans << '\n';break;}
			}
			if(ans2)cout << "Impossible\n";
			continue;
		}
		bool f0 = 0, f1 = 0, flwr = 0;
		for(int i = 1;i < s.size();i ++) f0 = (s[i] == '1' ? 1 : f0), f1 = (s[i] == '0' ? 1 : f1);
		if(!f0 || !f1) 
		{
			k = k - (n) * (n + 1) / 2 + 1;
			if(k < 0) {cout << "Impossible\n";continue;}
		}
		else
		{
			for(int i = 1;i < s.size();i ++)
			{
				for(int j = 1;j < s.size();j ++)
				{
					int nowi = i, nowj = j;flwr = 0;
					while((s[nowi] >= s[nowj] || (s[nowi] < s[nowj] && flwr)) && nowi <= n && nowj <= n)
					{
						flwr = s[nowi] > s[nowj] ? 1 : flwr;
						nowi ++;nowj ++;cnt[i][j] ++;
					}
				}	
			}
			cnt[1][1] --;
			for(int j = 1;j < s.size();j ++) k -= cnt[1][j];
			if(k < 0) {cout << "Impossible\n";continue;}
		}
	}
	return 0;
}
/*

0 1
7 2000
0000000
0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000010010101
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010


00000000010
00000000100010

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
