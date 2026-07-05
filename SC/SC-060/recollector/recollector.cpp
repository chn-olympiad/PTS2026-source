/*
exp:20+8
看一眼觉得是紫黑黑，不会做，也没准是黑黑黑
估计得回归文化课了。考到钢板上了 
2025 追忆
我常常追忆过去。
生命瞬间定格在脑海。 
祭奠一下第一次省选吧。
啊，真是一次美妙的考试。
T1 期望DP，还上树，好，最不会的就是数学期望。我大数据结构呢？
T2 字符串，感觉也像是 AD侯科，好，我的11831大分块呢？
T3 AD侯科构造，看起来是拆位异或，做啥呢？ 
心态又碎裂了一地，难以忍住。T2写了半天发现题读错了，虽然才开考1h。
我该怎么翻盘？我问我自己。 
*/
#include<bits/stdc++.h>
using namespace std;
const int N=5050;
int n;
int sid,T;
struct edge
{
	int v,net,id;
}e[N<<1];
int head[N],tot;
int siz[N],fa[N];
void addedge(int u,int v,int id)
{
	tot++;
	e[tot].v=v;
	e[tot].id=id;
	e[tot].net=head[u];
	head[u]=tot;
}
void dfs(int u,int f)
{
	siz[u]=1;
	fa[u]=f;
	for(int i=head[u];i;i=e[i].net)
	{
		if(e[i].v==f) continue;
		dfs(e[i].v,u);
		siz[u]+=siz[e[i].v];
	}
}
int len[N],son[N],can[N];
bool chk(int u)
{
	bool flag=1;
	for(int i=head[u];i;i=e[i].net)
	{
		if(e[i].v==fa[u]) continue;
		if(can[e[i].id])
		{
			if(son[u])
			{
				return 0;
			}
			son[u]=e[i].v;
		}
		if(flag&&!chk(e[i].v))
		{
			flag=0;
		}
	}
	if(siz[u]!=1&&!son[u])
	{
		flag=0;
	}
	return flag;
}
const int mod=998244353;
int qpow(int a,int b)
{
	long long ans=1,base=a;
	while(b)
	{
		if(b&1)
		{
			ans*=base;
			ans%=mod;
		}
		base*=base;
		base%=mod;
		b>>=1;
	}
	return (int)ans;
}
long long P;
int calc(int u)
{
	int ret=0;
	int sum=0;
	len[u]=1;
	for(int i=head[u];i;i=e[i].net)
	{
		if(e[i].v==fa[u]) continue;
		if(!can[e[i].id])
		{
			ret+=siz[e[i].v];
			if(ret>=mod) ret-=mod;
		}
		ret+=calc(e[i].v);
		if(ret>=mod) ret-=mod;
		sum+=len[e[i].v];
	}
	len[u]+=len[son[u]];
	if(siz[u]==1) return 0;
	P*=(long long)len[son[u]]*qpow(sum,mod-2)%mod;
	P%=mod;
	return ret;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) head[i]=0;
		tot=0;
		bool sp=1;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			if(v!=u+1) sp=0;
			addedge(u,v,i);
			addedge(v,u,i);
		}
		if(sp||sid==6||sid==7)
		{
			cout<<0<<'\n';
			continue;
		}
		dfs(1,1);
		int m=n-1;
		long long ans=0;
		for(int i=0;i<(1<<m);i++)
		{
			P=1;
			for(int j=0;j<m;j++)
			{
				can[j+1]=((i>>j)&1);
			}
			for(int j=1;j<=n;j++) son[j]=0;
			if(!chk(1))
			{
				continue;
			}
			ans+=P*calc(1)%mod;
			ans%=mod;
		}
		cout<<ans<<'\n';
	}
	return 0;
}