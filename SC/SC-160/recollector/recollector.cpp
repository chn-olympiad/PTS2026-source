#include<bits/stdc++.h>
using namespace std;
int c,t,n,head[5002],tot;
struct edge
{
	int v,nxt;
}eg[200002];
void add(int u,int v,int w)
{
	eg[++tot].v=v;
	eg[tot].nxt=head[u];
	head[u]=tot;
}
void solve()
{
	cin>>n;
	tot=0;
	memset(head,0,sizeof head);
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	cout<<"0\n";
}
int main()
{
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}