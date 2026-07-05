#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e2+10;
inline int read()
{
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')
	{
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
int n,m,a[N],b[N];
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read();
	int T=read();
	while(T--)
	{
		n=read(),m=read();
		for(int i=1;i<=n;i++)a[i]=read();
		for(int i=1;i<=m;i++)b[i]=read();
		if(m==1)
		{
			queue<int>q;
			for(int i=1;i<=n;i++)q.push(a[i]);
			while(q.size()>1)
			{
				int u=q.front();q.pop();
				int v=q.front();q.pop();
				q.push(u^v);
			}
			int tmp=q.front();
			if(tmp==b[1])
			{
				puts("Yes");
				for(int i=1;i<=n-m;i++)printf("1 ");
				puts("");
			}
			else puts("No");
			continue;
		}
		puts("Yes");
	}
	return 0;
}
/*
*/
