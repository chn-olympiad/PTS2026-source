#include<bits/stdc++.h>
#define ll long long
#define un unsigned
using namespace std;
ll c,t;
ll n,m,a[255],b[255];
bool vis[255];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	for(ll sb=1;sb<=t;++sb)
	{
		cin>>n>>m;
		ll all=0;
		for(ll i=1;i<=n;++i)cin>>a[i],all^=a[i];
		for(ll i=1;i<=m;++i)cin>>b[i],all^=b[i];
		if(all)
		{
			cout<<"No\n";continue;
		}
		if(n-m<=16)
		{
			bool ko=1;
			for(ll i=0;i<(1<<(n-m));++i)
			{
				deque<ll>k;
				for(ll i=1;i<=n;++i)k.emplace_back(a[i]);
				for(ll j=0;j<n-m;++j)
					if((i>>j)&1)
					{
						ll now=k.front();k.pop_front();
						now^=k.front();k.pop_front();
						k.emplace_back(now);
					}
					else
					{
						ll now=k.back();k.pop_back();
						now^=k.back();k.pop_back();
						k.emplace_front(now);
					}
				bool ok=1;
				for(ll i=1;i<=m;++i)ok&=(k.front()==b[i]),k.pop_front();
				if(ok)
				{
					ko=0;
					cout<<"Yes\n";
					for(ll j=0;j<n-m;++j)cout<<(((i>>j)&1)^1)+1<<' ';
					cout<<'\n';
					break;
				}
			}
			if(ko)cout<<"No\n";
		}
		else if(m==1)
		{
			cout<<"Yes\n";
			for(ll i=1;i<n;++i)cout<<1<<' ';
			cout<<'\n';
		}
		else if(m==2)
		{
			bool ok=0;
			for(ll l=1;l<=n&&!ok;++l)
				for(ll r=l;r<=n&&!ok;++r)
				{
					ll sum=0;
					for(ll i=l;i<=r;++i)sum^=a[i];
					if(sum==b[1]||sum==b[2])
					{
						memset(vis,0,sizeof(vis));
						vector<ll>o;
						deque<ll>k;
						for(ll i=1;i<=n;++i)k.emplace_back(a[i]);
						ll ls=l-1,rs=n-r;
						while(ls>1||rs>1)
						{
							while(ls>1)
							{
								ls-=2;
								o.emplace_back(1);
								ll now=k.front();k.pop_front();
								now^=k.front();k.pop_front();
								k.emplace_back(now);
								++rs;
							}
							while(rs>1)
							{
								rs-=2;
								o.emplace_back(2);
								ll now=k.back();k.pop_back();
								now^=k.back();k.pop_back();
								k.emplace_front(now);
								++ls;
							}
						}
						if(ls==1&&rs==1)continue;
						if(ls)ls=0,rs=r-l+1;
						else ls=r-l+1,rs=0;
						while(ls>1||rs>1)
						{
							while(ls>1)
							{
								ls-=2;
								o.emplace_back(1);
								ll now=k.front();k.pop_front();
								now^=k.front();k.pop_front();
								k.emplace_back(now);
								++rs;
							}
							while(rs>1)
							{
								rs-=2;
								o.emplace_back(2);
								ll now=k.back();k.pop_back();
								now^=k.back();k.pop_back();
								k.emplace_front(now);
								++ls;
							}
						}
						if(ls==1&&rs==1)continue;
						if(b[1]==k.front()&&b[2]==k.back())
						{
							ok=1;
							cout<<"Yes\n";
							for(auto it:o)cout<<it<<' ';
							cout<<'\n';
							break;
						}
					}
				}
			if(!ok)cout<<"No\n";
		}
		else if(7<=c&&c<=11)
		{
			ll nr=3;
			while(nr+1<=m&&a[nr+1]==b[nr+1])++nr;
			stack<ll>l,r;
			bool ko=0;
			for(ll i=nr+1;i<=n;++i)
			{
				++nr;
				ll val=0;
				bool ok=0;
				for(ll j=i;j<=n;++j)
				{
					val^=a[j];
					if((val==b[nr]&&(nr<m||j==n))&&(j-i+1)%3==1&&i!=j)
					{
						ok=1;
						for(ll k=i;k<=j;++k)r.emplace(nr);
						i=j;
						break;
					}
				}
				if(!ok)
				{
					ko=1;break;
				}
			}
			if(ko)
			{
				cout<<"No\n";continue;
			}
			cout<<"Yes\n";
			vector<ll>o;
			while(!r.empty())
			{
				ll nc=r.top();
				ll sz=0;
				while(!r.empty()&&r.top()==nc)++sz,r.pop();
				if(sz&1)
				{
					for(ll i=1;i<=sz/2;++i)o.emplace_back(2),l.emplace(nc);
					o.emplace_back(1);o.emplace_back(2);l.pop();
				}
				else
					for(ll i=1;i<=sz/2;++i)o.emplace_back(2),l.emplace(nc);
			}
			while(!l.empty())
			{
				ll ls=0,rs=0;
				ll nc=l.top();
				while(!l.empty()&&l.top()==nc)++ls,l.pop();
				while(ls>1||rs>1)
				{
					while(ls>1)
					{
						ls-=2;
						o.emplace_back(1);
						++rs;
					}
					while(rs>1)
					{
						rs-=2;
						o.emplace_back(2);
						++ls;
					}
				}
			}
			for(auto it:o)cout<<it<<' ';
			cout<<'\n';
		}//分段只能 %3=1 
		else 
		cout<<"No\n";//有解条件是极为苛刻的 2m>=n 的时候 
	}
}
//传说中阳光沐浴万物生长，风与飞鸟，自由飞翔 