#include<bits/stdc++.h>
using namespace std;
const int N=300;
int rd()
{
	int x=0,y=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')y=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1)+(x<<3)+(ch^48);
	return x*y;
}
int ct,t;
int n,m;
int a[N],b[N],opt[N],c[N<<1],pre[N],suf[N];
deque<int>dq;
void solve()
{
	int sum=0;
	for(int i=1;i<=n;i++)sum^=a[i];
	if(sum==b[1])
	{
		printf("Yes\n");
		for(int i=1;i<=n-1;++i)printf("1 ");
		puts("");
	} 
	else puts("No");
}
void solve2()
{
	suf[n+1]=0;
	for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
	for(int i=n;i>=1;--i)suf[i]=suf[i+1]^a[i];
	for(int i=1;i<=n;i++)
	{
		for(int j=n;j>=i+2;--j)
		{
			int x=pre[i]^suf[j];
			int y=pre[j-1]^pre[i];
		//	if((x==b[1]&&y==b[2])||(x==b[2]&&y==b[1]))
		}
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ct=rd();t=rd();
	while(t--)
	{
		bool res=0;
		n=rd();m=rd();
		for(int i=1;i<=n;i++)a[i]=rd();
		for(int i=1;i<=m;i++)b[i]=rd();
		if(m==1)
		{
			solve();
			continue;
		}
		/*
		if(m==2)
		{
			solve2();
			continue;
		}
		*/
		for(int i=0;i<(1<<n-m);i++)
		{
			for(int j=1;j<=n-m;++j)opt[j]=((i>>j-1)&1);
			for(int j=1;j<=n;++j)dq.push_back(a[j]);
			for(int j=1;j<=n-m;++j)
			{
				if(opt[j]==0)
				{
					int x=dq.front();dq.pop_front();
					int y=dq.front();dq.pop_front();
					dq.push_back(x^y);
				}
				else
				{
					int x=dq.back();dq.pop_back();
					int y=dq.back();dq.pop_back();
					dq.push_front(x^y);
				}
			}
			bool ck=0;
			for(int j=1;j<=m;j++)
			{
				int x=dq.front();dq.pop_front();
				if(x!=b[j]){ck=1;}
			}
			if(!ck)
			{
				puts("Yes");
				for(int j=1;j<=n-m;++j)printf("%d ",opt[j]+1);puts("");
				res=1;break;
			}
		}
		if(!res)puts("No");
	}

	return 0;
}

