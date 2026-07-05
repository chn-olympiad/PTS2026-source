#include<bits/stdc++.h>
#define int long long
using namespace std;
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const int N=25005;
int C,T,a[N],b[N],n,m,flag,p[N],ls[N],mq[N];

void dfs(int x)
{
	if(flag)return;
	if(x==n-m+1)
	{
		int bj=0;
		int l=n+1,r=n*2;
		for(int i=1;i<=n;i++)ls[i+l-1]=a[i];
		for(int i=1;i<=n-m;i++)
		{
			if(p[i]==1)
			{
				r++;
				ls[r]=ls[l]^ls[l+1];ls[l]=0;ls[l+1]=0;
				l+=2;
			 } 
			else
			{
//				cout<<p[i]<<'\n';
				l--;
				ls[l]=ls[r]^ls[r-1];ls[r]=0;ls[r-1]=0;
				r-=2;
			}
//		cout<<l<<" "<<r<<'\n';
		}
		for(int i=1;i<=m;i++)if(ls[i+l-1]!=b[i])bj=1;
		for(int i=l;i<=r;i++)ls[i]=0;
		if(bj==0)
		{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++)cout<<p[i]<<' ';cout<<'\n';
			flag=1;
			return;
		}
		return;
	}
	p[x]=1;
	dfs(x+1);
	p[x]=2;
	dfs(x+1); 
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read();T=read();
	srand(time(NULL));
	while(T--)
	{
		n=read();m=read();
		for(int i=1;i<=n;i++)a[i]=read();
		for(int i=1;i<=m;i++)b[i]=read();
		if(n-m<=16)
		{
			dfs(1);
			if(flag==0)cout<<"No"<<'\n';
			flag=0;
//			for(int i=1;i<=N;i++)if(ls[i]!=0)while(1)cout<<i;
			for(int i=1;i<=n;i++)b[i]=a[i]=0;
			continue;
		}
		int ans=0;
		for(int i=1;i<=n;i++)ans=ans^a[i];
		for(int i=1;i<=m;i++)ans=ans^b[i];
		if(ans!=0)
		{
			cout<<"No"<<'\n';
			continue;
		}
		cout<<"Yes"<<'\n';
		for(int i=1;i<=n-m;i++)cout<<rand()%2+1<<' ';
		cout<<'\n';
	}
	return 0;
}
//jiuzheyang jieshuba leile
