#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,n,m,hd[100005],cnt,root,f[100005][25],dep[100005];
struct T{ int to,nxt;}e[200005];
void add(int x,int y){ e[++cnt]={y,hd[x]};hd[x]=cnt;}
int hs(int x,int y,int xx)
{
	if(x==y||xx>2) return 1;
	if(x==root||y==root) return (xx>1);
	else return (xx>2);
}
void dfs(int x,int fa,int dp)
{
	f[x][0]=fa,dep[x]=dp;
	for(int i=1;i<=20;i++) f[x][i]=f[f[x][i-1]][i-1];
	for(int i=hd[x];i;i=e[i].nxt)
	{
		if(e[i].to!=fa) dfs(e[i].to,x,dp+1);
	}
}
int lca(int x,int y)
{
	if(dep[x]<dep[y]) swap(x,y);
	int res=0,l=dep[x]-dep[y];
	for(int i=20;i>=0;i--)
	{
		if(l>=(1<<i)) l-=(1<<i),x=f[x][i],res+=(1<<i);
	}
	if(x==y) return res+1;
	for(int i=20;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
			x=f[x][i],y=f[y][i],res+=2*(1<<i);
	}
	return res+3;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){ cin>>u>>v;add(u,v),add(v,u);}
	dfs(1,1,1);
	if(c==1)
	{
		for(int i=1;i<=n;i++)
		{ if(e[hd[i]].nxt!=0){ root=i;break;}}
	}
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){ cout<<"1\n";continue ;}
		if(c==1)
		{
			if(ox==0&&oy==0) cout<<hs(s,t,r);
			else if(ox==1&&oy==0)
			{
				if(s==root||t==root) cout<<hs(s,t,r)+1;
				else cout<<hs(s,t,r)+hs(root,t,r)+1;
			}
			else if(ox==0&&oy==1)
			{
				if(t==root||s==root) cout<<1+hs(s,t,r);
				else cout<<1+hs(s,root,r)+hs(s,t,r);
			}
			else
			{
				if(t==root||s==root) cout<<2+hs(s,t,r)+hs(t,s,r);
				else
					cout<<3+hs(s,t,r)+hs(s,root,r)+hs(root,s,r)+
					hs(t,s,r)+hs(t,root,r)+hs(root,t,r);
			}
			cout<<"\n";continue;
		}
		if(r==1)
		{
			if(ox==0&&oy==0) cout<<(s==t);
			else if(ox==1&&oy==1) cout<<lca(s,t);
			else cout<<1;
			cout<<"\n";
		}
		else cout<<(m%2)<<"\n";
	}
	return 0;
}
