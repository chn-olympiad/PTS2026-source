#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
//#define int long long
#define gc() (p1==p2&&(p2=(p1=ibuf)+fread(ibuf,1,1<<20,stdin),p1==p2)?EOF:*p1++)
char ibuf[1<<20],*p1,*p2;
inline void read(int &x)
{
	int ch=gc();bool f=0;x=0;
	for(;!isdigit(ch);ch=gc())if(ch=='-')f=1;
	for(;isdigit(ch);ch=gc())x=x*10+ch-'0';
	if(f)x=-x;
} 
template<typename ...Args>
inline void read(int &x,Args&...args)
{
	read(x);read(args...);
}

//
const int N=250+12,mod=998244353;
int C,T,a[N],b[N],n,m,v[N],fl,ans[N];
void solve()
{
	deque<int>q;
	rep(i,1,n)q.push_back(a[i]);
	rep(i,1,n-m)
	{
		if(v[i]==1)
		{
			int a,b;
			a=q.front();q.pop_front();
			b=q.front();q.pop_front();
			q.push_back(a^b);
		}
		else
		{
			int a,b;
			a=q.back();q.pop_back();
			b=q.back();q.pop_back();
			q.push_front(a^b);
		}
	}
	rep(i,1,m)
	{
		int t=q.front();q.pop_front();
		if(t!=b[i])return;
	}
	fl=1;
	rep(i,1,n-m)ans[i]=v[i];
 } 
void dfs(int u)
{
	if(u==n-m+1)
	{
		solve();
		return;
	}
	v[u]=1;
	dfs(u+1);
	v[u]=2;
	dfs(u+1); 
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>C>>T;
	while(T--)
	{
		fl=0;
		cin>>n>>m;
		rep(i,1,n)cin>>a[i];
		rep(i,1,m)cin>>b[i];
		if(n<m)
		{
			cout<<"No\n";
			continue;
		}
		if(C==3)
		{
			int tmp=0;
			rep(i,1,n)tmp^=a[i];
			if(tmp==b[1])
			{
				cout<<"Yes\n";
				rep(i,1,n-m)cout<<1<<' ';
				cout<<'\n'; 
			}
			else cout<<"No\n";
			continue;
		}
		dfs(1);
		if(fl)
		{
			cout<<"Yes\n";
			rep(i,1,n-m)cout<<ans[i]<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
	}


	return 0;
}