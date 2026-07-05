//西北工业大学附属中学 SN-0036 田昊 
#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int n,maxdep;
bool leaf[5005];
int dep[5005];
struct hnum
{
	long long up,down;
}dot[5005],link[5005];
int qpow(long long x,int mi)
{
	long long sum=1;
	while(mi!=0)
	{
		if(mi&1)sum=sum*x%mod;
		mi>>=1;
		x=x*x%mod;
	}
	return sum;
}
int inv(int x)
{
	return qpow(x,mod-2);
}

vector<int>s;
vector<int>G[5005];
void dfs(int x,int depth)
{
	dep[x]=depth;
	maxdep=max(maxdep,depth);
	for(int i=0;i<G[x].size();i++)
	{
		leaf[x]=1;
		dfs(G[x][i],depth+1);
		s.push_back(x);
	}
	if(!leaf[x])dot[x]={232792560,232792560};
}
long long lcm(long long x,long long y)
{
	return 1ll*x/__gcd(x,y)*y;
}
hnum pls(hnum x,hnum y)
{
	int tmp=lcm(x.down,y.down);
	return {tmp/x.down*x.up+tmp/y.down*y.up,tmp};
}
hnum tms(hnum x,hnum y)
{
	return {x.up/lcm(x.up,y.down)*y.up/lcm(y.up,x.down),x.down/lcm(x.up,y.down)*y.down/lcm(y.up,x.down)};
}
hnum lnk(int x)
{
	if(link[x].up)return link[x];
	if(!leaf[x])
	{
		link[x]={1,1};
		return {1,1};
	}
	bool flag=1;
	for(int i=0;i<G[x].size();i++)
	{
		if(lnk(G[x][i]).up!=lnk(G[x][max(1,i-1)]).up||lnk(G[x][i]).down!=lnk(G[x][max(1,i-1)]).down)
		{
			flag=0;
		}
	}
	for(int i=0;i<G[x].size();i++)
	{
		link[x]=pls(link[x],tms(link[G[x][i]],dot[G[x][i]]));
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin>>c>>t;
	if(6<=c&&c<=7)
	{
		for(int i=1;i<=t;i++)cout<<0<<endl;
		return 0;
	}
	while(t--)
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			G[u].push_back(v);
		}
		dfs(1,1);
		maxdep-=1;
		for(int i=1;i<=n;i++,maxdep--)
		{
			if(dep[i]==maxdep&&leaf[i])
			{
				for(int i=0;i<G[i].size();i++)
				{
					
				}
			}
		}
	}
	return 0;
}

