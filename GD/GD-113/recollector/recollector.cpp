#include<cstdio>
#include<algorithm>
#include<iostream>
#include<vector>
#include<unordered_set>
#include<map>
using namespace std;
const long long mod=998244353;
vector<long long>graph[5010],layer[5010];
// unordered_set<long long>lens[5010];
// unordered_map<long long,long long>f;
map<pair<vector<long long>,long long>,long long>bz;
long long n,backpack[5010],inv[5010],siz[5010],dep[5010],son[5010],ans,fa[5010];
// int f2[5010][5010],g[5010];
// long long get(long long i,long long j,long long k)
// {
// 	return (i<<37ll)+(j<<19ll)+(k<<5ll);
// }
long long mod_pow(long long a,long long b)
{
	long long res=1;
	while(b)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
// void dfs1(long long now,long long fa)
// {
// 	siz[now]=1;
// 	if(graph[now].size()==1)
// 	{
// 		f[get(now,0,1)]=1;
// 		f2[now][1]=1;
// 		lens[now].insert(1);
// 		return;
// 	}
// 	long long son=0;
// 	for(long long i=0;i<graph[now].size();i++)
// 	{
// 		long long to=graph[now][i];
// 		if(to==fa) continue;
// 		son++;
// 		dfs1(to,now);
// 		siz[now]+=siz[to];
// 		g[now]=(1ll*g[now]+1ll*g[to]*siz[to]%mod)%mod;
// 		for(auto j:lens[to]) lens[now].insert(j+1);
// 	}
// 	for(long long i=0;i<graph[now].size();i++)
// 	{
// 		long long ban=graph[now][i];
// 		if(ban==fa) continue;
// 		for(long long j=0;j<=n;j++) backpack[j]=0;
// 		backpack[0]=1;
// 		for(auto to:graph[now])
// 		{
// 			if(to==ban||to==fa) continue;
// 			for(auto j:lens[to])
// 				for(long long k=n;k>=j;k--)
// 					backpack[k]=backpack[k-j]*f2[to][j]%mod;
// 		}
// 		for(auto j:lens[ban])
// 			for(long long k=son-1;k<=n-j;k++)
// 			{
// 				long long tmp=backpack[k]*j%mod*inv[k+j]%mod;
// 				f[get(now,ban,j+1)]=(f[get(now,ban,j+1)]+tmp)%mod;
// 				g[now]=(1ll*g[now]+tmp)%mod;
// 			}
// 	}
// 	for(auto to:graph[now])
// 	{
// 		if(to==fa) continue;
// 		for(long long j=0;j<=n;j++)
// 			f2[now][j]=(1ll*f2[now][j]+f[get(now,to,j)])%mod;
// 	}
// }
void dfs(long long now,long long fa)
{
	::fa[now]=fa;
	dep[now]=dep[fa]+1;
	layer[dep[now]].push_back(now);
	for(auto to:graph[now])
	{
		if(to==fa) continue;
		dfs(to,now);
	}
}
void work(long long);
void work2(long long i,long long cur)
{
	if(i==layer[cur].size()||(i==layer[cur].size()-1&&graph[layer[cur][i]].size()==1))
	{
		work(cur-1);
		return;
	}
	long long tot=0,now=layer[cur][i];
	for(auto j:graph[now]) tot+=siz[j];
	for(auto j:graph[now])
	{
		if(j==fa[now]) continue;
		// cur_pro=cur_pro*siz[j]%mod*inv[tot]%mod;
		son[now]=j;
		siz[now]=siz[j]+1;
		work2(i+1,cur);
		son[now]=0;
		siz[now]=1;
		// cur_pro=tmp;
	}
}
void update_ans(long long now,long long fa,vector<long long>pro,long long cur_pro,long long cnt)
{
	// ans=(ans+cur_pro*cnt%mod)%mod;
	if(!bz.count(make_pair(pro,now)))
	{
		bz[make_pair(pro,now)]=1;
		ans=(ans+cur_pro*cnt%mod)%mod;
		// for(long long i=1;i<=n;i++) cerr<<son[i]<<' ';
		// cerr<<':';
		// cerr<<now<<' '<<cur_pro*cnt%mod<<'\n';
	}
	long long tot=0;
	for(auto to:graph[now])
	{
		if(to==fa) continue;
		tot+=siz[to];
	}
	long long tmp=siz[son[now]]%mod*inv[tot]%mod;
	pro.push_back(son[now]);
	cur_pro=cur_pro*tmp%mod;
	for(auto to:graph[now])
	{
		if(to==fa) continue;
		update_ans(to,now,pro,cur_pro,cnt+(to!=son[now]));
	}
}
void work(long long cur)
{
	if(cur==0)
	{
		update_ans(1,0,vector<long long>(),1,0);
		return;
	}
	work2(0,cur);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	long long c,T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		bz.clear();
		// f.clear();
		for(long long i=1;i<=n;i++)
		{
			graph[i].clear();
			layer[i].clear();
			// lens[i].clear();
			inv[i]=mod_pow(i,mod-2);
			siz[i]=dep[i]=son[i]=fa[i]=0;
			// g[i]=0;
			// for(long long j=0;j<=n;j++) f2[i][j]=0;
		}
		bool checkA=1;
		for(long long i=1;i<n;i++)
		{
			long long u,v;
			cin>>u>>v;
			if(u!=i||v!=i+1) checkA=0;
			graph[u].push_back(v);
			graph[v].push_back(u);
		}
		if(checkA)
		{
			cout<<"0\n";
			continue;
		}
		if(n<=500)
		{
			dfs(1,0);
			ans=0;
			long long mx=(*max_element(dep+1,dep+n+1));
			for(long long i=1;i<=n;i++)
				if(graph[i].size()==1)
					siz[i]=1;
			work(mx-1);
			// cerr<<'\n';
			cout<<ans<<'\n';
		}
		// dfs1(1,0);
		// cout<<g[1]<<'\n';
	}
}

/*
#include<cstdio>
#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;
const long long mod=998244353;
vector<long long>graph[5010];
long long n,fa[5010],dep[5010],f2[5010][5010],f3[5010][5010],backpack[5010][5010],g[5010][5010];
vector<pair<long long,long long>>f[5010][5010],tmp[5010];
long long mod_pow(long long a,long long b)
{
	long long res=1;
	while(b)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void dfs1(long long now,long long fa)
{
	dep[now]=dep[fa]+1;
	::fa[now]=fa;
	if(graph[now].size()==1)
	{
		f[now][1].push_back({0,1});
		f2[now][1]=1;
		f3[now][0]=1;
		return;
	}
	for(auto to:graph[now])
	{
		if(to==fa) continue;
		dfs1(to,now);
		for(long long i=0;i<=n;i++) backpack[to][i]=0;
		backpack[to][0]=1;
		if(!(graph[to].size()==1))
		{
			for(long long j=1;j<=n;j++)
				if(!f[to][j].empty()) tmp[to].push_back({j,f2[to][j]});
		}
		else tmp[to].push_back({1,1});
	}
	// need to process f2 afterwards
	for(long long i=0;i<=n;i++) backpack[0][i]=0,f2[now][i]=f3[now][i]=0;
	backpack[0][0]=1;
	long long siz=0;
	for(long long i=0;i<graph[now].size();i++)
	{
		long long to=graph[now][i];
		if(to==fa) continue;
		siz++;
		for(long long j=i-1;j>=0;j--)
		{
			long long to2=graph[now][j];
			if(to2==fa) continue;
			for(auto [len,pro]:tmp[to])
				for(long long k=n;k>=len;k--)
					backpack[to2][k]=backpack[to2][k-len]*pro%mod;
		}
		for(long long k=1;k<=n;k++) backpack[to][k]=backpack[0][k];
		for(auto [len,pro]:tmp[to])
			for(long long k=n;k>=len;k--)
				backpack[0][k]=backpack[0][k-len]*pro%mod;
	}
	for(auto to:graph[now])
	{
		if(to==fa) continue;
		for(auto [len,pro]:tmp[to])
		{
			for(long long i=(siz>1?1:0);i<=n-len;i++)
			{
				if(!backpack[to][i]) continue;
				long long tmp_val=backpack[to][i]*pro%mod*len%mod*mod_pow(i+len,mod-2)%mod;
				f[now][len+1].push_back({to,tmp_val});
				f2[now][len+1]=(f2[now][len+1]+tmp_val)%mod;
				f3[now][to]=(f3[now][to]+tmp_val)%mod;
			}
		}
	}
}
int main()
{
	freopen("recollector1.in","r",stdin);
	ios::sync_with_stdio(0);
	long long c,T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n;
		for(long long i=1;i<=n;i++)
		{
			graph[i].clear();
			for(long long j=1;j<=n;j++) f2[i][j]=0;
		}
		for(long long i=1;i<n;i++)
		{
			long long u,v;
			cin>>u>>v;
			graph[u].push_back(v);
			graph[v].push_back(u);
		}
		for(long long i=1;i<=n;i++)
			for(auto j:graph[i])
				f[i][j].clear();
		dfs1(1,0);
		long long ans=0;
		for(long long i=1;i<=n;i++)
		{
			long long cur=i,path=0;
			while(cur!=1)
			{
				long long fa=::fa[cur];
				long long tmp=(mod+1-f3[fa][cur])%mod;
				path=(path+tmp)%mod;
				cur=fa;
			}
			ans=(ans+path)%mod;
		}
		cout<<ans<<'\n';
	}
}*/