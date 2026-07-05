#include<iostream>
#include<cstdio>
using namespace std;
const int MAXN = 1e3+8;
int c0,t,n,m,a[MAXN],b[MAXN],c[MAXN],ans[MAXN],pf[MAXN],q;
bool flag2;
void dfs(int w)
{
	if(flag2)return;
	if(w > n-m)
	{
		int l = 1+n,r = 2*n;
		for(int i = 1;i <= n;i++)c[i+n] = a[i+n];
		for(int i = 1;i <= n-m;i++)
		{
			if(ans[i])r -= 2,l -= 1,c[l] = c[r+1]^c[r+2];
			else l += 2,r += 1,c[r] = c[l-1]^c[l-2];
		}
		for(int i = l;i <= r;i++)if(c[i] != b[i-l+1])return;
		flag2 = 1;
		cout<<"Yes\n";
		for(int i = 1;i <= n-m;i++)cout<<ans[i]+1<<" ";
		cout<<"\n";
	}
	ans[w] = 0;
	dfs(w+1);
	ans[w] = 1;
	dfs(w+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c0>>t;
	while(t--)
	{
		cin>>n>>m,q = 0;
		for(int i = 1;i <= n;i++)cin>>a[i+n],pf[i] = pf[i-1]^a[i];
		for(int i = 1;i <= m;i++)cin>>b[i],q ^= b[i];
		if(m == 1&&q == pf[n]){
			cout<<"Yes\n";
			for(int i = 1;i <= n-m;i++)cout<<ans[i]+1<<" ";
			cout<<"\n";
			continue;
		}
		else if(m == 1)
		{
			cout<<"No\n";
			continue;
		}
		flag2 = 0;
		dfs(1);
		if(!flag2)cout<<"No\n";
	}
	return 0;
}
