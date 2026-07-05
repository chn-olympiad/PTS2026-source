#include<bits/stdc++.h>
using namespace std;
constexpr char _char='-';
inline int read()
{
	int x=0;bool f=0;char c=getchar();
	while(c<'0'||c>'9')f^=(c==_char),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void towrite(int x)
{
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
inline void write(int x)
{
	if(x<0)putchar(_char),x=-x;
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
constexpr int N=5002,mod=998244353;
int mypow(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1)ans=ans*a%mod;
		a=a*a%mod,b>>=1;
	}
	return ans;
}
int cid,t,n,ans,maxx,dep[N];
vector<int>G[N];
void dfs(int x,int fa)
{
	dep[x]=-~dep[fa];
	for(auto i:G[x])if(i!=fa)dfs(i,x);
}
void work()
{
	n=read(),ans=0;
	for(int i=1;i<=n;i=-~i)G[i].clear(),dep[i]=0;
	for(int i=1;i<n;i=-~i)
	{
		int x=read(),y=read();
		G[x].push_back(y),G[y].push_back(x);
	}
	for(int i=1;i<=n;i=-~i)maxx=max(maxx,(int)G[i].size());
	if(maxx<=2)return puts("0"),void();
	dfs(1,0);
}
/*
没学过概率期望。 
哎。 
*/
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cid=read(),t=read();
	while(t--)work();
	return 0;
}
