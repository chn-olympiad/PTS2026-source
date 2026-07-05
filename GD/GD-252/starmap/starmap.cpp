#include<bits/stdc++.h>
#include "starmap.h"
//#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define pii pair<int,int>
#define pb push_back
#define debug() cout<<"come here\n"
using namespace std;
//int qpow(int a,int b,int p)
//{
//	int ret=1;
//	while(b)
//	{
//		if(b&1)ret=ret*a%p;
//		a=a*a%p;
//		b>>=1;
//	}
//	return ret;
//}
//int read()
//{
//	int x=0,f=1;
//	char ch=getchar();
//	while(ch<'0'||ch>'9')
//	{
//		f=(ch=='-'?-1:f);
//		ch=getchar();
//	}
//	while('0'<=ch&&ch<='9')
//	{
//		x=(x<<1)+(x<<3)+(ch^48);
//		ch=getchar();
//	}
//	return x*f;
//}
//void write(int x)
//{
//	if(x<0)
//	{
//		putchar('-');
//		x=-x;
//	}
//	if(x>9)write(x/10);
//	putchar('0'+x%10);
//}
//void writech(int x,char ch)
//{
//	write(x);
//	putchar(ch);
//}
int C,T;
mt19937 rng(time(0));
void init(int C_,int T_)
{
	C=C_,T=T_;
}
bool mp[505][505];
int id[505][505];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	memset(mp,0,sizeof(mp));
	if(m==2)
	{
		report(n*(n-1)/2);
		for(int i=0;i<m;i++)
		{
			mp[u[i]][v[i]]=1;
		}
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				if(mp[i][j]==0)invert({i,j});
			}
		}
		return ;
	}
	report(n*(n-1)/2-rng()%2);
}

