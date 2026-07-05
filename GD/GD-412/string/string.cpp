#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 1e6;

int C, T;

int n, k;

int s[N];

int ans[N];
int tmp[N];

int m;

bool ok;

void dfs(int x)
{
	if(x == 0)
	{
		bool ap = false;
		int pos = 0;
		for(int i(1); i + n - 1 <= m; ++i)
		{
			bool book = true;
			
			int j = i + n - 1;
			
			for(int p(i); p <= j; ++p)
				if(ans[p] != s[p - i + 1]){book = false; break;}
				
			if(!book)continue;
			
			ap = true;
			break;	
		}
		
		if(!ap)return;
		
		int res(0);
		
		for(int i(1); i <= m; ++i)
		{
			bool limit = true;
			
			for(int p(1); p < n && p + i - 1 <= m; ++p)
			{
				if(ans[p + i - 1] > s[p] && limit)break;
				if(ans[p + i - 1] < s[p])limit = false;
				res++;
			}
			
			if(i + n - 1 > m)continue;
			if(limit && ans[n + i - 1] >= s[n])continue;
			
			res += m - n - i + 2;
		}
		
		if(res == k)ok = true;
		
		return;
	}
	
	if(ok)return;
	ans[x] = 0; dfs(x - 1);
	if(ok)return;
	ans[x] = 1; dfs(x - 1);
}

void Sol1()
{
	ok = false;
	
	for(int i(n); i <= 15; ++i)
	{
		m = i;
		dfs(i);
		
		if(ok)
		{
			for(int j(1); j <= m; ++j)
				cout << ans[j];
			cout << '\n';
			return;
		}
	}
	
	cout << "Impossible\n";
}

ll g[200];

ll f[2026];
int nxt[2][2026];

void Sol2()
{
	int sum = n * (n + 1) / 2 - 1;
	if(k < sum)return cout << "Impossible\n", void();
	
	for(int i(n); 1 ; ++i)
	{
		ll res = sum;
		res += 1LL * (n - 1) * (i - n);
		
//		if(res > k)cout << res << '\n';
		if(res > k)break;
		if(res == k)
		{
			for(int j(1); j <= i; ++j)
				cout << 0;
			cout << '\n';
			return;
		}
	}
	
	for(int i(1); i < n; ++i)
		g[i] = g[i - 1] + i;
		
	int l = 1e9;
	int cnt = 0;
		
	for(int p(n); 1LL * (n - 1) * (p - n) + sum <= k; ++p)
	{
		int K = k - 1LL * (n - 1) * (p - n) - sum;
			
		memset(f, 0x3f, sizeof f);
		memset(nxt, -1, sizeof nxt);
		
		f[0] = 0;
		
		for(int i(1); i < n; ++i)
			for(int j(g[i]); j <= K; ++j)
			{
				if(f[j] > f[j - g[i]] + 1)
				{
					f[j] = f[j - g[i]] + 1;
					nxt[0][j] = j - g[i];
					nxt[1][j] = i;
				}
			}
			
		if(f[K] != f[2025])
		{
			cnt = 0;
			for(int i(1); i <= p; ++i)
				tmp[++cnt] = 0;
			tmp[++cnt] = 1;
			
			for(int i(K); i != -1; i = nxt[0][i])
			{
				for(int j(1); j <= nxt[1][i]; ++j)
					tmp[++cnt] = 0;
				tmp[++cnt] = 1;
			}
			
			if(l > cnt)
			{
				for(int i(1); i <= cnt; ++i)
				ans[i] = tmp[i];
				l = cnt;
				cnt = 0;
			}
		}
	}
	
	if(l != 1e9)
	{
		while(ans[l] == 1)l--;
		for(int i(1); i <= l; ++i)
		cout << ans[i];
		cout << '\n';
		return;
	}
		
		
	cout << "Impossible\n";
}

void Sol()
{
	memset(nxt, 0, sizeof nxt);
	
	cin >> n >> k;

	for(int i(1); i <= n; ++i)
	{
		char c;
		cin >> c;
		
		s[i] = c - '0';
	}

	if(C <= 3)Sol1();
	if(C >= 4 && C <= 6)Sol2();
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin.tie(0) -> ios::sync_with_stdio(false);

	cin >> C >> T;
	
	while(T--)Sol();
	
	return 0;
}
