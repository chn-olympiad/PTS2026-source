#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define eb emplace_back
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define per(i,y,x) for(int i=(y);i>=(x);i--)
#define debug(...) fprintf(stderr,__VA_ARGS__)
bool memst;
namespace IsaacX
{
	#define N 205
	int TEST;
	int n,m;string s;
	int a[N],b[N],mn,ans[N];
	void check(int len)
	{
		bool sub=0;
		rep(i,1,len-n+1)
		{
			bool flag=1;
			rep(j,1,n) if(b[i+j-1]^a[j]) {flag=0;break;}
			if(flag) {sub=1;break;}
		}
		if(!sub) return ;
		int cnt=0;
		rep(i,1,len)
		{
			rep(j,i,len)
			{
				if(b[j]<a[j-i+1])
					{cnt+=len-j+1;break;}
				if(b[j]>a[j-i+1]) break;
				if(j-i+1==n) break;cnt++;
			}
			if(cnt>m) return ;
		}
		if(cnt==m)
		{
			if(len<mn)
			{
				mn=len;
				rep(i,1,len) ans[i]=b[i];
			}
		}
	}
	void dfs(int dep)
	{
		if(dep>15||dep>=mn) return;
		b[dep]=0;check(dep);dfs(dep+1);
		b[dep]=1;check(dep);dfs(dep+1);
	}
	void solve1()
	{
		dfs(1);
		if(mn==1e9) cout<<"Impossible\n";
		else
		{
			rep(i,1,mn) cout<<ans[i];
			cout<<'\n';
		}
	}
	void solve()
	{
		cin>>n>>m>>s;mn=1e9;
		rep(i,1,n) a[i]=s[i-1]=='1';
		if(TEST<=3) return solve1();
	}
	void MAIN()
	{
		int T;cin>>TEST>>T;
		while(T--) solve();
	}
}bool memed;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	IsaacX::MAIN();
	debug("%.2lfms %.2lfMB",1000.*clock()/CLOCKS_PER_SEC,
		abs(&memst-&memed)/1024./1024);
}