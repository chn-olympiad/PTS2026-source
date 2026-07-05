#include<bits/stdc++.h>
//#define int long long
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
using namespace std;
const int N=250+10,KK=2000+10,inf=1e9;
bool MS;int id,used;
inline void Min(int&u,int v){v<u?u=v:u;}
int n,m;
int a[N],b[N];
namespace force
{
	int ans[N];
	int p[N];
	int h[N];
	int ls[N];
	int tag;
	void check()
	{
		rep(i,1,n)h[i]=a[i];
		rep(w,1,n-m)
		{
			if(p[w]==1)
			{
				rep(i,3,n-w+1)ls[i-2]=h[i];
				ls[n-w]=(h[1]^h[2]);
			}
			else
			{
				rep(i,1,n-w-1)ls[i+1]=h[i];
				ls[1]=(h[n-w]^h[n-w+1]);
			}
			rep(i,1,n-w)h[i]=ls[i];
		}
		rep(i,1,m)
		if(h[i]!=b[i])return;
//		rep(i,1,n-m)cout<<p[i]<<" ";cout<<'\n';
		if(!tag)
		rep(i,1,n-m)ans[i]=p[i];
		tag=1;
	}
	void dfs(int deep)
	{
		if(deep==n-m+1)
		{
			check();
			return;
		}
		p[deep]=1;
		dfs(deep+1);
		p[deep]=2;
		dfs(deep+1);
	}
	void getans()
	{
		tag=0;
		dfs(1);
		if(tag)
		{
			cout<<"Yes\n";
			rep(i,1,n-m)cout<<ans[i]<<(i==n-m?"":" ");
			cout<<'\n';
		}
		else
		{
			cout<<"No\n";
		}
	}
}
void solve()
{
	cin>>n>>m;
	rep(i,1,n)
	{
		cin>>a[i];
	}
	rep(i,1,m)cin>>b[i];
	if(m==1)
	{
		int tot=0;
		rep(i,1,n)
		{
			tot^=a[i];
		}
		if(tot==b[1])
		{
			cout<<"Yes\n";
			rep(i,1,n-1)cout<<"1 ";
			cout<<'\n';
		}
		else cout<<"No\n";
	}
	else if(id<=2)force::getans();
//	f[]
}
bool MT;
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T=1;
	cin>>id>>T;
	while(T--)
		solve();
	cerr<<(&MS-&MT)/1048576.0<<"MB "<<clock()<<"ms\n";
	
}
/*
你说得对，但是我Dovish，这个鬼机器编译要10s，调T1直接红温了，后边两题特殊性质都拼不出来，遂爆炸。

那我还能说什么，的确是没有料到吧，谁能想到我把一切决策都做到最优了但是还是载在了机器这里。

虽然大家都这样，但是可能我确实心态差一点吧，反正是没法去noi了。

祝愿，sinewatt，鲤鱼江，NATO，前路顺利。

Dovish先走一步了。

*/
