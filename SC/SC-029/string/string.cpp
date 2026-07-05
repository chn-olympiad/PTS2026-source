#include<bits/stdc++.h>
using namespace std;
const int N = 200,K = 3000;
int n,k;
int dp[K + 5],lst[K + 5];
int ans;
char c[N + 5],nc[K + 5],ansc[K + 5];
int calc(int m,int n)
{
	if(m < n)return m * (m + 1) / 2;
	return (m + m - n + 2) * (n - 1) / 2;
}
int nxt[K + 5];
int Calc(int n,int m,char *c)
{
	int now = 0;
	nxt[0] = n - 1;
	for(int i = 1,l = 0,r = 0;i < n;i++)
	{
		if(r < i)nxt[i] = 0;
		else nxt[i] = min(r - i,nxt[i - l]);
		while(i + nxt[i] < n&&c[i + nxt[i]] == c[nxt[i]])nxt[i]++;
		if(nxt[i] > r)r = nxt[i],l = i;
	}
	for(int i = m;i < n;i++)
	{
		if(nxt[i] >= m)now += m - 1;
		else
		{
			if(i + nxt[i] < n&&c[i + nxt[i]] < c[nxt[i]])
				now += n - i;
			else now += nxt[i];
		}
	}
	if(now == k&&n - m < ans)
	{
		ans = n - m;
		for(int i = m;i < n;i++)
			ansc[i - m] = nc[i];
	}
	return now;
}
void solve()
{
	cin>>n>>k;
	cin>>c;
	int flag = 0;
	for(int i = 0;i < n;i++)
		if(c[i] == '1')flag = 1;
	if(!flag)
	{
		if(n == 1)
		{
			if(!k)cout<<"0\n";
			else cout<<"Impossible\n";
			return;
		}
		memset(dp,0x3f,sizeof(dp));
		for(int i = n;i <= k;i++)
			if(calc(i,n) <= k)dp[calc(i,n)] = i,lst[calc(i,n)] = i;
		for(int i = 1;i <= n;i++)
		{
			int now = calc(i,n);
			for(int j = 0;j <= k;j++)
				if(j + now <= k&&dp[j + now] > dp[j] + i + 1)
					dp[j + now] = dp[j] + i + 1,
					lst[j + now] = i;
		}
		if(dp[k] >= 1e9)
		{
			cout<<"Impossible\n";
			return;
		}
		for(int i = k;i > 0;i -= calc(lst[i],n))
		{
			if(i != k)cout<<"1";
			for(int j = 1;j <= lst[i];j++)
				cout<<"0";
		}
		cout<<"\n";
		return;
	}
	ans = 1e9;
	for(int nl = 0;nl <= 12;nl++)
	for(int sl = 0;sl < (1 << nl);sl++)
	for(int nr = 0;nl + nr <= 12;nr++)
	for(int sr = 0;sr < (1 << nr);sr++)
	{
		int l = 0,r = 65;
		while(l <= r)
		{
			int mid = l + r >> 1;
			int m = 0;
			for(int i = 0;i < n;i++)
				nc[m++] = c[i];
			for(int i = 0;i < nl;i++)
				nc[m++] = (sl >> i & 1) + '0';
			for(int i = 0;i < mid;i++)
				nc[m++] = '0';
			for(int i = 0;i < n;i++)
				nc[m++] = c[i];
			for(int i = 0;i < nr;i++)
				nc[m++] = (sr >> i & 1) + '0';
			int now = Calc(m,n,nc);
			if(now < k)l = mid + 1;
			else r = mid - 1;
		}
	}
	if(ans >= 1e9)cout<<"Impossible\n";
	else
	{
		for(int i = 0;i < ans;i++)cout<<ansc[i];
		cout<<"\n";
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int id,t;
	cin>>id>>t;
	while(t--)solve();
}
/*
g++ -o string string.exe -O2 -std=c++14 -static
*/