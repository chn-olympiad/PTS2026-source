#include<bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 3010;
int n,k;string str;

namespace Solve1
{
	char ch[15];int i;
	bool flag = 0;
	void dfs(int u)
	{
		if(u == i + 1)
		{
			bool res = 0;
			for(int j = 1;j + n - 1 <= i;j++)
			{
				bool pjw = 1;
				for(int k = j;k <= j + n - 1;k++)if(ch[k] != str[k - j])pjw = 0;
				if(pjw){res = 1;break;}
			}
			if(!res)return ;
			int cnt = 0;
			for(int j = 1;j <= i;j++)
			{
				for(int k = 1;j + k - 1 <= i;k++)
				{
					bool pjw = 0;
					for(int t = 1;t <= min(n,k);t++)
					{
						if(ch[t + j - 1] > str[t - 1]){pjw = 1;}
						if(ch[t + j - 1] < str[t - 1])cnt += (!pjw),pjw = 1;
					}
					if(!pjw && k < n)cnt++;
				}
			}
			if(cnt == k && !flag)
			{
				for(int i = 1;i < u;i++)cout << ch[i];
				cout << '\n';
				flag = 1;
			}
			return ;
		}
		ch[u] = '0';dfs(u + 1);
		ch[u] = '1';dfs(u + 1);
	}
	void solve()
	{
		flag = 0;
		for(i = n;i <= 15;i++)
		{
			dfs(1);
			if(flag)return ;
		}
		cout << "Impossible\n";
	}
}

namespace Solve2
{
	string ans;
	int dp[maxn];
	int calc(int mid){return (mid >= n ? (n - 1) * (2 * mid - n + 2) / 2 : mid * (mid + 1) / 2);}
	int get(int l,int k)
	{
		int L = l,R = k,ans = -1;
		while(L <= R)
		{
			int mid = L + R >> 1;
			if(calc(mid) <= k)ans = mid,L = mid + 1;
			else R = mid - 1;
		}
		return ans;
	}
	int pos[maxn],rt[maxn];
	void solve()
	{
		ans = "";
		if(n * (n + 1) / 2 > k)return cout << "Impossible\n",void();
		for(int i = 1;i <= k;i++)
		{
			int pjw = get(1,i);dp[i] = 1e17;
			if(calc(pjw) == i)dp[i] = pjw,pos[i] = 0,rt[i] = pjw;
			for(int j = 1;j <= i;j++)if(dp[i] > dp[j] + dp[i - j] + 1)pos[i] = j,dp[i] = dp[j] + dp[i - j] + 1;
		}
		vector<int> ans;queue<int> q;
		q.push(k);
		while(!q.empty())
		{
			int u = q.front();q.pop();
			if(!pos[u])ans.push_back(rt[u]);
			else q.push(pos[u]),q.push(u - pos[u]);
		}
		for(int v = 0;v < ans.size();v++){int i = ans[v];for(int j = 1;j <= i;j++)cout << '0';if(v != ans.size() - 1)cout << "1";}
		cout << '\n';
	}
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin >> c >> t;
	while(t--)
	{
		cin >> n >> k >> str;
		if(1 <= c && c <= 3)Solve1::solve();
		else if(4 <= c && c <= 6)Solve2::solve();
		else
		{
			if(n * (n + 1) / 2 > k)cout << "Impossible\n";
			else cout << str << '\n'; 
		}
	}
	return 0;
}
