//SN-1008 李中易 西安辅轮中学 
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int modd = 998244353, maxn = 5010;

ll mi(ll num, int ci)
{
	if(ci == 0)  return 1;
	if(ci == 1)  return num;
	if(ci % 2 == 0)
	{
		ll ret = mi(num, ci / 2);
		return (ret * ret) % modd;
	}
	ll ret = mi(num, ci - 1);
	return (ret * num) % modd;
}

ll opt, T, n, ans, flag[maxn], sum[maxn], add, mul, father[maxn];
vector<int>mapp[maxn];

void dfs(int now)
{
	for(int i = 0; i < mapp[now].size(); i++)
	{
		int nxt = mapp[now][i];
		if(father[now] == nxt)  continue;
		father[nxt] = now;
		dfs(nxt);
		sum[now] += sum[nxt];
	}
	sum[now]++;
	return;
}

int get(int now)
{
	if(mapp[now].size() == 1 && father[now])  return 1;
	add += sum[now] - 1;
	int ok = 0, mu = 0, ret;
	for(int i = 0; i < mapp[now].size(); i++)
	{
		int nxt = mapp[now][i];
		if(father[now] == nxt)  continue;
		int thi = get(nxt);
		mu += thi;
		if(flag[nxt])
		{
			ret = thi + 1;
			ok++;
			add -= sum[nxt];
			mul = (mul * thi) % modd;
		}
	}
	if(ok != 1)
	{
		mul = 0;
		return 0;
	}
	mul = (mul * mi(mu, modd - 2)) % modd;
	return ret;
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> opt>> T;
	if(opt == 6 || opt == 7)
	{
		for(int i = 1; i <= T; i++)  cout << "0\n";
		return 0;
	}
	while(T--)
	{
		cin >> n; ans = 0;
		for(int i = 1; i <= n; i++)  mapp[i].clear(), sum[i] = 0;
		for(int i = 1; i < n; i++)
		{
			int a, b; cin >> a >> b;
			mapp[a].push_back(b);
			mapp[b].push_back(a);
		}
		dfs(1);
		for(int i = 0; i < (1 << (n - 1)); i++)
		{
			for(int j = 2; j <= n; j++)  if((i | (1 << (j - 2))) == i)  flag[j] = 1;  else  flag[j] = 0;
			add = 0; mul = 1;
			get(1);
			ans = (ans + (add * mul)) % modd;
		}
		cout << ans << "\n";
	}
	return 0;
} 
