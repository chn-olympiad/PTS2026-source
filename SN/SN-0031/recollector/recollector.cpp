//SN-0031 何昊雨铮 西安铁一中国际合作学校 
#include<bits/stdc++.h>
using namespace std;
#define int long long
inline int read()
{
	char cc;
	while(1){cc=getchar();if(('0'<=cc&&cc<='9')||cc=='-')break;}
	int sum=0,flag=1;
	cc=='-'?flag=-1:sum=cc^48;
	while(1){cc=getchar();if(cc<'0'||'9'<cc)break;sum=(sum<<1)+(sum<<3)+(cc^48);}
	return sum*flag;
}
inline void print(int x)
{
	if(!x)putchar('0');
	if(x<0){putchar('-');x=-x;}
	int cntt=0,numm[25];
	while(x){numm[++cntt]=x%10;x/=10;}
	for(int i=cntt;i>=1;i--)putchar('0'+numm[i]);
	putchar('\n');
}
const int N=5005,mod=998244353;
int c,t,n,tot,head[N],u,v,ret,ans,siz[N],f[N],g[N],dep[N],sum,f2[N][N];
struct node
{
	int next,to;
}edge[N<<1];
void add(int from,int to)
{
	tot++;
	edge[tot].to=to;
	edge[tot].next=head[from];
	head[from]=tot;
	return;
}
int qpow(int a,int b)
{
	ret=1;
	while(b)
	{
		if(b&1)
			ret=ret*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ret;
}
void dfs(int x,int fa)
{
	siz[x]=dep[x]=1;
	for(int i=head[x];i;i=edge[i].next)
	{
		int y=edge[i].to;
		if(y==fa)
			continue;
		dfs(y,x);
		siz[x]+=siz[y];
		dep[x]=max(dep[x],dep[y]+1);
		
	}
	sum=0;
	for(int i=head[x];i;i=edge[i].next)
	{
		int y=edge[i].to;
		if(y==fa)
			continue;
//		for(int j=0;j<=sum;j++)
//			for(int k=1;k<=dep[y];k++)
//				g[j+k]=f[j]
	}
}
signed main()
{
//	freopen("recollector3.in","r",stdin);
//	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	while(t--)
	{
		n=read();
		for(int i=1;i<n;i++)
		{
			u=read(),v=read();
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		print(ans);
		for(int i=1;i<=tot;i++)
			edge[i]={0,0};
		tot=ans=0;
		for(int i=1;i<=n;i++)
			head[i]=0;
	}

	return 0;
}
//0 2
//5
//1 2
//1 3
//2 4
//2 5
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8

