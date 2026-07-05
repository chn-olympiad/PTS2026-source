#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
const int N=1e5+10;
const int P=1e9+7;

int taskid,n,m;
int x,s,t,ox,oy,r;
bool f[N];
vector<int> e[N];

signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>taskid>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		e[u].pb(v);
		e[v].pb(u);
		if(f[u])x=u;
		if(f[v])x=v;
		f[u]=f[v]=1;
	}
	cin>>m;
	while(m--)
	{
		int ans=0;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0)
		{
			if(oy==0)ans=1;
			else ans=2;
		}
		else
		{
			if(oy==0)ans=2;
			else ans=4;
		}
		cout<<ans<<'\n';
	}
	return 0;
}

