#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int c,n,m,cnte;
int head[maxn],du[maxn];
struct EDGE{
	int v,nxt;
}e[maxn<<1];
void adde(int u,int v)
{
	e[cnte]={v,head[u]};
	head[u]=cnte++;
}
int read()
{
	int ret=0,w=1;char ch=0;
	while(ch<'0'||ch>'9') {if(ch=='-') w=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {ret=(ret<<3)+(ret<<1)+(ch^48);ch=getchar();}
	return ret*w;
}
void inpu()
{
	n=read();
	for(int i=1,u,v;i<n;i++)
	{
		u=read(),v=read();
		du[u]++,du[v]++;
		adde(u,v);adde(v,u);
	}
}
void deal()
{
	m=read();
	while(m--)
	{
	}
}
void solve()
{
	inpu();
	dfs();
	deal();
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int t=1;
	while(t--) solve();
	return 0;
}