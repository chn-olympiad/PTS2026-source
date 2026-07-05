#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T;
int n;
vector<int>e[5010];
constexpr int mod=998244353;
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return res;
}
int f[5010][5010],ff[5010][5010],g[5010][5010],tot[5010],dfn[5010],cnt=0,L[5010],R[5010],id[5010];
int son[5010][5010];
int go[5010];
int dep[5010],sd[5010],sz[5010];
int ans=0;
int cur[5010];
void calc(int x,int now,int p,int sum){
//	if(1.0*clock()/CLOCKS_PER_SEC>5.0)cout<<x<<endl;
	if(x==tot[now]+1){
		for(int i=1;i<=tot[now];i++){
			for(int j=L[son[now][i]];j<=R[son[now][i]];j++){
//				cout<<now<<' '<<id[j]<<' '<<g[now][id[j]]<<endl;
//				g[now][id[j]]=(g[now][id[j]]+g[son[now][i]][id[j]]*(go[i])%mod*p%mod)%mod;
			}
//			cout<<"+"<<now<<' '<<i<<' '<<sum<<' '<<go[i]<<' '<<p<<" "<<ksm(sum,mod-2)<<endl;
			f[now][i]=(f[now][i]+(sum-go[i])*p%mod*ksm(sum,mod-2)%mod)%mod;
//			cout<<f[now][i]<<endl;
			ff[now][son[now][i]]=(ff[now][son[now][i]]+(go[i])*p%mod*ksm(sum,mod-2)%mod)%mod;
//			cout<<ff[now][son[now][i]]<<endl;
		}
		return;
	}
//	cout<<"----------"<<now<<endl;
//	for(int i=L[son[now][x]];i<=R[son[now][x]];i++){
//		ss+=go[x];
//		cout<<"*"<<id[i]<<' '<<go[x]<<endl;
//	}
	for(int i=L[son[now][x]];i<=R[son[now][x]];i++){
		go[x]=dep[id[i]]-dep[now];
//		cout<<"/"<<x<<' '<<id[i]<<' '<<now<<' '<<go[x]<<endl;
		//calc(x+1,now,p*(R[son[now][x]]-L[son[now][x]]+1)%mod,sum+go[x]);
//		g[now][id[i]]=(go[x])%mod*ksm(sd[now],mod-2)%mod;
//		cout<<now<<' '<<id[i]<<' '<<g[now][id[i]]<<endl;
//		g[now][id[i]]=g[son[now][x]][id[i]]*(go[x])%mod*ksm(sd[now],mod-2)%mod;
//		cout<<now<<' '<<i<<' '<<go[x]<<endl;
//		cout<<now<<' '<<sd[now]<<endl;
//		cout<<"/"<<son[now][x]<<" "<<id[i]<<' '<<go[x]<<' '<<g[son[now][x]][id[i]]<<endl;
//		cout<<now<<' '<<x<<' '<<(R[son[now][x]]-L[son[now][x]]+1)<<' '<<R[now]-L[now]+1<<' '<<g[son[now][x]][id[i]]<<' '<<g[now][id[i]]<<endl;
//		cur[x]=id[i];
//		if(son[now][x]!=id[i])
//		g[now][id[i]]=ff[x][son[now][x]]*g[son[now][x]][id[i]]%mod;
//		cout<<x<<' '<<son[now][x]<<' '<<id[i]<<' '<<g[son[now][x]][id[i]]<<endl;
		calc(x+1,now,p*(g[son[now][x]][id[i]])%mod,sum+go[x]);
		
	}
}
void dfs(int x,int fa){
//	cout<<x<<' '<<fa<<endl;
	sz[x]=1;
	dep[x]=dep[fa]+1;
	if(e[x].size()==1&&e[x][0]==fa){
		dfn[x]=++cnt;
		id[cnt]=x;
//		cout<<"///////////"<<x<<' '<<e[x].size()<<endl;
		L[x]=cnt;
		g[x][x]=1;
	}else L[x]=cnt+1;
	tot[x]=0;
	for(int v:e[x]){
		if(v==fa)continue;
		dfs(v,x);
		sz[x]+=sz[v];
		son[x][++tot[x]]=v;
		go[v]=0;
	}
	R[x]=cnt;
	for(int i=L[x];i<=R[x];i++)sd[x]=(sd[x]+dep[id[i]]-dep[x])%mod;
//	if(!tot[x])return;
	for(int i=L[x];i<=R[x];i++){
		g[x][id[i]]=(dep[id[i]]-dep[x])%mod*ksm(sd[x],mod-2)%mod;
		if(x==id[i])g[x][x]=1;
//		cout<<"--"<<x<<' '<<id[i]<<' '<<g[x][id[i]]<<endl;
	}
	calc(1,x,1,0);
	for(int j=1;j<=tot[x];j++){
		int v=son[x][j];
		for(int i=L[v];i<=R[v];i++){
			if(x!=id[i])g[x][id[i]]=ff[x][v]*g[v][id[i]]%mod;
//			cout<<x<<' '<<id[i]<<' '<<g[x][id[i]]<<' '<<ff[x][v]<<' '<<g[v][id[i]]<<endl;
		}
	}
		
	int t=0;
	for(int v:e[x]){
		if(v==fa)continue;
		t++;
//		cout<<x<<' '<<v<<" "<<f[x][t]<<endl;
		ans=(ans+f[x][t]*sz[v]%mod)%mod;
	}
}
signed main(){
//	cout<<ksm(4,mod-2)%mod<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1;i<=n;i++){
			tot[i]=sd[i]=0;
			for(int j=1;j<=n;j++){
				f[i][j]=ff[i][j]=g[i][j]=0;
			}
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		cnt=0;
		ans=0;
		dfs(1,0);
		cout<<ans<<endl;
	}
	
	
	return 0;
}
/*
枚举每一个点，然后对于每一个点找到向 1 的路径中的每条边为轻边的期望加起来 
显然不行，下面的对上面的有影响 
其实问题就相当于 

每一个点是重儿子的概率是不是他的深度的期望除以父节点子树内深度和期望啊 
好吧，画了半天，它伪了 
考虑换计算方法，对于每一个点，算出它与子树内的叶子节点的为重链的期望 
然后是不是就可以计算出这个点和父节点是轻边的概率了 

0 1
5
1 2
1 3
2 4
2 5

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/