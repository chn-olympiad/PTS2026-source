#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int n,m,k,p,num[N],ID,T;
bool g[N][N];
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void report(int c);
void invert(vector<int> s);
void starmap(int N,int M,int K,int P,vector<int> U,vector<int> V)
{
	vector<array<int,3> > oper;
	n=N,m=M,k=K,p=P;
	for(int i=1;i<=m;i++)
	{
		int u=U[i-1],v=V[i-1];
		g[u][v]=g[v][u]=1;
	}
	for(int i=1;i<=n;i++)
	{
		g[i][i]=1;
		num[i]=0;
		for(int j=1;j<=n;j++) if(!g[i][j]) num[i]++;
	}
	int ans=m;
	while(1)
	{
		int x=0,y=0,z=0;
		for(int i=1;i<=n;i++)
		{
			if(num[i]>=2)
			{
				x=i;
				break;
			}
		}
		if(!x) break;
		for(int i=1;i<=n;i++)
		{
			if(!g[x][i])
			{
				if(!y) y=i;
				else if(!z) z=i;
				else break;
			}
		}
		
		ans+=2*(!g[x][z]+!g[y][z]+!g[x][y])-3;
		g[x][y]^=1;
		g[x][z]^=1;
		g[y][z]^=1;
		g[y][x]^=1;
		g[z][y]^=1;
		g[z][x]^=1;
		oper.push_back({x,y,z});
		
		num[x]=0;
		for(int i=1;i<=n;i++) if(!g[x][i]) num[x]++;
		num[y]=0;
		for(int i=1;i<=n;i++) if(!g[y][i]) num[y]++;
		num[z]=0;
		for(int i=1;i<=n;i++) if(!g[z][i]) num[z]++;
	}
	report(ans);
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++) g[i][j]=0;
	}
	for(auto x:oper)
	{
		vector<int> res;
		res.push_back(x[0]);
		res.push_back(x[1]);
		res.push_back(x[2]);
		invert(res);
	}
}
void init(int c,int t)
{
	ID=c,T=t;
}
//int main()
//{
//	freopen("starmap4.in","r",stdin);
////	freopen(".out","w",stdout);
//	int ID=read(),T=read();
//	while(T--) solve();
//	return 0;
//}
