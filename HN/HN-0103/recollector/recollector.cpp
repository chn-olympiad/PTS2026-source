#include<bits/stdc++.h>
using namespace std;
#define int long long 

inline int read()
{
	int x(0);
	char ch(getchar());
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}

int qpow(int x,int y,const int p)
{
	if(y==0)
		return 1;
	int tmp=qpow(x,y>>1,p);
	if(y&1)
		return tmp*tmp%p*x%p;
	return tmp*tmp%p;
}

const int N=5005,mod=998244353;
int n,E[N],p[N],ans[N];
vector<int>nbr[N];

void dfs(int cur,int fa)
{
	int se=0;
	for(int nxt:nbr[cur])
	{
		if(nxt==fa)
			continue;
		dfs(nxt,cur);
		se=(se+E[nxt])%mod;
	}
	if(se==0)
	{
		E[cur]=1;
		return ;
	}
	se=qpow(se,mod-2,mod);
	E[cur]=0;
	for(int nxt:nbr[cur])
	{
		if(nxt==fa)
			continue;
		p[nxt]=se*E[nxt]%mod;
		E[cur]=(E[cur]+p[nxt]*(E[nxt]+1)%mod)%mod;
	}
	return ;
}

void get_ans(int cur,int fa)
{
	ans[cur]=((p[cur]*ans[fa]%mod+(1+mod-p[cur])*(ans[fa]+1)%mod)%mod+mod)%mod;
	for(int nxt:nbr[cur])
		if(nxt!=fa)
			get_ans(nxt,cur);
	return ;
}

inline void Work()
{
	n=read();
	for(int i=1;i<=n;i++)
		E[i]=ans[i]=p[i]=0,nbr[i].clear();
	for(int i=1;i<n;i++)
	{
		int u(read()),v(read());
		nbr[u].push_back(v);
		nbr[v].push_back(u);
	}
	dfs(1,0);
	ans[1]=0;
	for(int x:nbr[1])
		get_ans(x,1);
	int sum=0;
	for(int i=1;i<=n;i++)
		sum=(sum+ans[i])%mod;//,cerr<<i<<" "<<ans[i]<<" "<<p[i]<<" "<<E[i]<<"\n";
	// cerr<<"\n";
	cout<<sum<<"\n";
	return ;
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c(read()),t(read());
	while(t--)
		Work();
	return 0;
}