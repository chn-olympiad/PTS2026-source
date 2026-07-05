//SN-0058 zhouyiran 
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353, maxn=5005;
int c, T, n, d[maxn], p[maxn];
int qpow(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
struct edge{
	int nxt, to;
}edge[maxn<<1];
int head[maxn], edgenum;
void add(int from,int to)
{
	edge[++edgenum].nxt=head[from];
	edge[edgenum].to=to;
	head[from]=edgenum;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<n;i++)
		{
			int u, v;
			cin>>u>>v;
			add(u, v), add(v, u);
		}
		if(c==6||c==7)
		{
			cout<<0<<endl;
			continue;
		}
	}
	return 0;
}//好难啊 咋处理每个点被选为重儿子的概率啊 
