/*
check in last 15min：
1.freopen
2.long long
3.long long overflow
4.array outsize
5.function return value
6.time check
*/
#include<bits/stdc++.h>
using namespace std;
#define int long long
namespace florr
{
	#define rep(i,l,r,k) for(int i=l;i<=r;i+=k)
	#define rrep(i,r,l,k) for(int i=r;i>=l;i-=k)
	#define loop(i,st,ed,nxt) for(int i=st;i!=ed;i=nxt)
	#define fastio ios_base::sync_with_stdio(false),cin.tie(0)
}
constexpr int N=255;
int id;
int a[N],b[N];
void init()
{
	
}
void solve()
{
	int n,m;
	cin>>n>>m;
	rep(i,1,n,1)cin>>a[i];
	rep(i,1,m,1)cin>>b[i];
	if(id<=2)
	{
		rep(s,0,(1<<(n-m))-1,1)
		{
			deque<int>q;
			rep(i,1,n,1)q.emplace_back(a[i]);
			rep(i,0,n-m-1,1)if(s&(1<<i))
			{
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
			else
			{
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			bool flg=1;
			rep(i,1,m,1)if(q[i-1]!=b[i])
			{
				flg=0;
				break;
			}
			if(flg)
			{
				cout<<"Yes\n";
				rep(i,0,n-1-m,1)cout<<((s>>i)&1)+1<<' ';
				cout<<'\n';
				return ;
			}
		}
		cout<<"No\n";
		return ;
	}
	int xum=0;
	rep(i,1,n,1)xum^=a[i];
	if(xum==b[1])
	{
		cout<<"Yes\n";
		rep(i,1,n-m,1)cout<<1<<' ';
		cout<<'\n';
	}
	else cout<<"No\n";
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	//freopen("night.in","r",stdin);
	//freopen("night.out,"w",stdout);
	fastio;
	int T=1;
	cin>>id>>T;
	init();
	rep(i,1,T,1)
	{
		
		solve();
		
	}
}
