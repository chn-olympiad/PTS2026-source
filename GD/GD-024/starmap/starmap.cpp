#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define mp make_pair
#define vii vector<int>
#define pb push_back
#define ppb pop_back
#define vpi vector<pii>
#define fi first
#define sec second
#define qii queue<int>
using namespace std;
void init(int c,int y){return ;}
void report(int c);
void invert(std::vector<int> s);
const int N=505;
int a[N][N],s[N];
struct OP{int x,y,z;};
vector<OP>o;
vector<vii>myo;
void op1(vii x)
{
	int s=(int)x.size()-1;
	for(int i=0;i<=s;i++)for(int j=i+1;j<=s;j++)a[x[i]][x[j]]^=1,a[x[j]][x[i]]^=1;
	myo.pb(x);
}
void O(int x,int y,int z)
{
	o.pb((OP){x,y,z});
	if(a[x][y])s[x]--,s[y]--;
	else s[x]++,s[y]++;
	if(a[x][z])s[x]--,s[z]--;
	else s[x]++,s[z]++;
	if(a[y][z])s[y]--,s[z]--;
	else s[y]++,s[z]++;
	a[x][y]^=1,a[x][z]^=1,a[y][z]^=1;
	a[y][x]^=1,a[z][x]^=1,a[z][y]^=1;
}
//void dfs(int x,int y)
//{
//	vis[x]=1;
//	for(int i=0;i<=k;i++)
//	{
//		if(x<=i&&y<=k-i)
//		{
//			int X=x-i+(k-i),Y=y-(k-i)+i;
//			if(X<=k&&!vis[X])from[X]=i,dfs(X,Y);
//		}
//	}
//}
void starmap(int n,int m,int k,int p,vii u,vii v)
{
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)a[i][j]=(i!=j);
	for(int i=0;i<m;i++)a[u[i]][v[i]]^=1,a[v[i]][u[i]]^=1;
	for(int i=1;i<=n;i++)s[i]=0;
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)s[i]+=a[i][j];
	if(k==3)
	{
		o.clear();
		while(1)
		{
			int num=0;
			for(int i=1;i<=n;i++)if(s[i]>=2)num=i;
			if(!num)break;
			int x=0,y=0;
			for(int i=1;i<=n;i++)
			{
				if(a[num][i]&&x==0)x=i;
				else if(a[num][i]){O(num,x,i);break;}
			}
		}
		int S=0;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)S+=(a[i][j]^1);
		report(S);
		for(OP i:o)invert(std::vector<int>{i.x,i.y,i.z});
		return ;
	}
//	myo.clear();
//	for(int i=1;i<=n-k+1;i++)
//	{
//		vii inc;
//		for(int j=i+1;j<=n;j++)if(a[i][j])inc.pb(j);
//		while((int)inc.size()>=k-1)
//		{
//			vii now;
//			for(int I=1;I<=k-1;I++)now.pb(inc.back()),inc.ppb();
//			now.pb(i),op1(now);
//		}
//		for(int i=0;i<=k;i++)vis[i]=0;
//		int siz=inc.size(),res=n-i-siz;
//		vis[siz]=1,dfs(siz,res);
//		int num=0;
//		for(int i=0;i<=k;i++)if(vis[i]){num=i;break;}
//		
//	}
//	int S=0;
//	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)S+=(a[i][j]^1);
//	report(S);
//	for(vii i:myo)invert(i);
//	report(n*(n-1)/2-ans);
}
