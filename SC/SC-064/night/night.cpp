#include<bits/stdc++.h>
using namespace std;
const int maxn=3e2+10;
int C,t,n,m;
int a[maxn],b[maxn],c[maxn];
deque<int>q;
int read()
{
	int ret=0,w=1;char ch=0;
	while(ch<'0'||ch>'9') {if(ch=='-') w=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') {ret=(ret<<3)+(ret<<1)+(ch^48);ch=getchar();}
	return ret*w;
}
void inpu()
{
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
}
bool dfs(int step)
{
	if(step==n-m+1)
	{
		q.clear();
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			if(c[i]==1)
			{
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}else
			{
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		int cnt=0;
		for(int i:q)
		{
	//		cout<<"i="<<i<<'\n';
			if(i!=b[++cnt]) return false;
		}
	//	cout<<'\n';
		return true;
	}else
	{
		c[step]=1;
		if(dfs(step+1)) return true;
		c[step]=2;
		if(dfs(step+1)) return true;
		return false;
	}
}
void solve()
{
	inpu();
	if(dfs(1))
	{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("%d ",c[i]);
		printf("\n");
	}else printf("No\n");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read(),t=read();
	while(t--) solve();
	return 0;
}