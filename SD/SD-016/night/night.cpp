#include<iostream>
#include<algorithm>
#include<cstring>
#include<cstdio>
#define LL long long
const int maxn=255;
using namespace std;
int n,m,C;
LL a[maxn],b[maxn],c[1000];
LL read()
{
	LL l=0,k=1;
	char ch=getchar();
	while (ch<'0'||ch>'9')
	{
		if (ch=='-') k=-1;
		ch=getchar();
	}
	while (ch>='0'&&ch<='9')
	{
		l=l*10+ch-'0';
		ch=getchar();
	}
	return l*k;
}
bool ok(int S)
{
	int st=n+1,ed=n*2;
	for (int i=1;i<=n;i++) c[n+i]=a[i];
	for (int i=1;i<=n-m;i++)
	{
		if (S&1)
		{
			c[--st]=(c[ed]^c[ed-1]);
			ed-=2;
		}
		else
		{
			c[++ed]=(c[st]^c[st+1]);
			st+=2;
		}
		S>>=1;
	}
	for (int i=1;i<=m;i++) if (b[i]!=c[st-1+i]) return 0;
	return 1;
}
void mian()
{
	memset(c,0,sizeof(c));
	n=read();m=read();
	for (int i=1;i<=n;i++) a[i]=read();
	for (int i=1;i<=m;i++) b[i]=read();
	if (n==m)
	{
		for (int i=1;i<=m;i++) if (a[i]!=b[i])
		{
			cout<<"No"<<endl;
			return;
		}
		cout<<"Yes"<<endl<<endl;
		return;
	}
	if (C==3)
	{
		LL v=0;
		for (int i=1;i<=n;i++) v^=a[i];
		if (v==b[1])
		{
			cout<<"Yes"<<endl;
			for (int i=1;i<=n-m;i++) cout<<1<<" ";cout<<endl;
		}
		else cout<<"No"<<endl;
		return;
	}
	if (C>3)
	{
		LL val=0;
		for (int i=1;i<=n;i++) val^=a[i];
		for (int i=1;i<=m;i++) val^=b[i];
		if (val)
		{
			cout<<"No"<<endl;
			return;
		}
		cout<<"Yes"<<endl;
		for (int i=1;i<=n-m;i++) cout<<1<<" ";cout<<endl;
		return;
	}
	int ed=(1<<(n-m))-1;
	for (int i=0;i<=ed;i++)
	{
		if (ok(i))
		{
			cout<<"Yes"<<endl;
			while (n!=m)
			{
				cout<<1+(i&1)<<" ";
				n--;i>>=1;
			}
			cout<<endl;
			return;
		}
	}
	cout<<"No"<<endl;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read();
	int T=read();
	while (T--) mian();
	return 0;
}
/*
0 1
7 2
3 3 5 6 1 2 8
11 3

*/
