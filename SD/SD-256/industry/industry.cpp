#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N=2010;
int n,m,c;
vector<int> g[N],s[N];

bool cmp(int x,int y)
{
	if(!s[x].size())
	{
		if(s[y].size()) return 1;
		else return 0;
	}
	if(!s[y].size()) return 0;
	sort(s[x].begin(),s[x].end(),cmp);
	sort(s[y].begin(),s[y].end(),cmp);
	reverse(s[x].begin(),s[x].end());
	reverse(s[y].begin(),s[y].end());
	for(int i=0;i<min(s[x].size(),s[y].size());i++)
	{
		if(cmp(s[x][i],s[y][i])) return 1;
		else if(cmp(s[y][i],s[x][i])) return 0;
	}
	return s[x].size()<s[y].size();
}

void dfs(int u,int fa)
{
	for(int v:g[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		s[u].push_back(v);
	}
}

int solve(int rt,int x,int rk)
{
	dfs(rt,0);
	int cnt=0;
	for(int i=1;i<=n;i++)
	{
		if(cmp(x,i)) cnt++;
	}
	return cnt+1;
}

signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin); 
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	while(m--)
	{
		int st,t,ox,oy,r;
		cin>>st>>t>>ox>>oy>>r;
		for(int i=1;i<=n;i++) s[i].clear();
		cout<<(solve(st,t,r)<=r)<<"\n";
	}
	return 0;
}
/*
[75,100)+0+8=[83,108)
È¼¾¡ÁË
    A    	FFFFFF   	OOO
   A A   	FF         O   O
  AAAA   	FFFFF  	  O    O
 A   A   	FF   	  O   O
A    Away   FFrom     OOOI
*/
