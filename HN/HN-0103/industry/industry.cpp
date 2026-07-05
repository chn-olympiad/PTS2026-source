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

const int N=2e5+5;
int c,n;

inline int solve_star(int x,int y,int r,int g)
{
	if(r==n)
		return 1;
	if(x==y)
		return 1;
	if(r==1)
		return 0;
	if(x==g)
		return 1;
	if(y==g)
		return 1;
	return r>=3;
}

inline void Work1()
{
	int g=-1;
	int a(read()),b(read());
	if(n==2)
		g=a;
	else
	{
		int c(read()),d(read());
		if(a==c||a==d)
			g=a;
		else
			g=b;
	}
	for(int i=3;i<n;i++)
		int x(read()),y(read());
	int m(read());
	while(m--)
	{
		int s(read()),t(read()),ox(read()),oy(read()),r(read());
		vector<int>X,Y;
		if(ox==0||s==t)
			X.push_back(s);
		else if(s==g||t==g)
			X.push_back(s^t^g),X.push_back(g);
		else
			X.push_back(s),X.push_back(g),X.push_back(t);
		if(oy==0||s==t)
			Y.push_back(t);
		else if(s==g||t==g)
			Y.push_back(s^t^g),Y.push_back(g);
		else
			Y.push_back(s),Y.push_back(g),Y.push_back(t);
		int ans=0;
		for(int x:X)
			for(int y:Y)
				ans+=solve_star(x,y,r,g);
		cout<<ans<<"\n";
	}
	return ;
}

int deg[N],dep[N],dp[N][21];
vector<int>nbr[N];

void pre_lca(int x,int fa)
{
	dep[x]=dep[fa]+1;
	dp[x][0]=fa;
	for(int j=1;(1<<j)<=dep[x];j++)
		dp[x][j]=dp[dp[x][j-1]][j-1];
	for(int nxt:nbr[x])
		if(nxt!=fa)
			pre_lca(nxt,x);
	return ;
}

inline int lca(int x,int y)
{
	if(dep[x]>dep[y])
		swap(x,y);
	for(int i=20;i>=0;i--)
		if(dep[dp[y][i]]>=dep[x])
			y=dp[y][i];
	if(x==y)
		return y;
	for(int i=20;i>=0;i--)
		if(dp[x][i]!=dp[y][i])
			x=dp[x][i],y=dp[y][i];
	return dp[x][0];
}

inline int getdis(int x,int y)
{
	return dep[x]+dep[y]-(dep[lca(x,y)]<<1);
}

inline void Work2()
{
	for(int i=1;i<n;i++)
	{
		int x(read()),y(read());
		nbr[x].push_back(y);
		nbr[y].push_back(x);
	}
	pre_lca(1,0);
	int m(read());
	while(m--)
	{
		int s(read()),t(read()),ox(read()),oy(read()),r(read());
		if(ox==0&&oy==0)
		{
			if(s==t)
				cout<<"1\n";
			else
				cout<<"0\n";
		}
		else if(ox+oy==1)
			cout<<"1\n";
		else  //ox=oy=1;
			cout<<getdis(s,t)+1<<"\n";
	}
	return ;
}

signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(),n=read();
	if(c==1)
	{
		Work1();
		return 0;
	}
	Work2();
	return 0;
}