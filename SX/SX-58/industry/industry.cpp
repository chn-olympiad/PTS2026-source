#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,head[N],num=0,m,x[N],y[N],x_s=0,y_s=0,ans=0,pre[N],dep[N],son[N];
struct edg{
	int nxt,to;
} edge[N*2];
void add(int from,int to)
{
	edge[++num].nxt=head[from];
	edge[num].to=to;
	head[from]=num;
}
void ch1(int s,int t)
{
	queue<int> q;
	q.push(s);
	memset(pre,0,sizeof(pre));
	while(!q.empty())
	{
		int u=q.front();
		q.pop();
		if(u==t) break;
		for(int i=head[u],v;i!=0;i=edge[i].nxt)
		{
			v=edge[i].to;
			if(v!=pre[u]) {q.push(v);pre[v]=u;}
		}
	}
	while(t!=pre[s]) {x[++x_s]=t;t=pre[t];}
}
void ch2(int s,int t)
{
	queue<int> q;
	q.push(s);
	memset(pre,0,sizeof(pre));
	while(!q.empty())
	{
		int u=q.front();
		q.pop();
		if(u==t) break;
		for(int i=head[u],v;i!=0;i=edge[i].nxt)
		{
			v=edge[i].to;
			if(v!=pre[u]) {q.push(v);pre[v]=u;}
		}
	}
	while(t!=pre[s]) {y[++y_s]=t;t=pre[t];}
}
void dfs(int x,int fa)
{
	dep[x]=dep[fa]+1;
	for(int i=head[x],v;i!=0;i=edge[i].nxt)
	{
		v=edge[i].to;
		if(v!=fa) {dfs(v,x);son[x]=son[x]+1+son[v];}
	}
}
int check(int c,int d)
{
	memset(son,0,sizeof(son));
	memset(dep,0,sizeof(dep));
	dfs(c,0);
	int res=1;
	for(int i=1;i<=n;i++)
	{
		if(son[d]<son[i]) res+=1;
	}
	return res;
}
long long read()
{
	long long res=0,sign=1;
	char c=getchar();
	while(c<'0' || c>'9') {if(c=='-') sign=-1;c=getchar();}
	while(c>='0' && c<='9') {res=res*10+(c-'0');c=getchar();}
	return sign*res;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();n=read();
	for(int i=1,u,v;i<n;i++)
	{
		u=read();v=read();
		add(u,v);
		add(v,u);
	}
	m=read();
	for(int i=1,s,t,ox,oy,r;i<=m;i++)
	{
		memset(x,0,sizeof(x));
		memset(y,0,sizeof(y));
		x_s=0;y_s=0;
		ans=0;
		s=read();
		t=read();
		ox=read();
		oy=read();
		r=read();
		if(ox) ch1(s,t);
		else {x[1]=s;x_s=1;}
		if(oy) ch2(s,t);
		else {y[1]=t;y_s=1;}
		for(int j=1;j<=x_s;j++)
		{
			for(int k=1;k<=y_s;k++)
			{
				if(check(x[j],y[k])<=r) ans+=1;
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}