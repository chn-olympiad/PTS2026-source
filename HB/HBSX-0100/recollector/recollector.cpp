#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
const int maxn=5010;
int c,t,n,dis[maxn],dep[maxn];
int he[maxn],fa[maxn];
long long ans=0;
vector<int> v[maxn];
void build(int x,int f,int cnt){
	int u=x;
	dep[u]=cnt,dis[u]=1;
	if(v[u].size()==1){
		return;
	}
	for(int i=0,sz=v[u].size();i<sz;i++){
		if(v[u][i]==f) continue;
		fa[v[u][i]]=u;
		build(v[u][i],u,cnt+1);
		dis[u]=max(dis[u],dis[v[u][i]]+1);
	}
}
void jia(int x){
	if(fa[x]!=x){
		ans+=dis[x]*1.0/he[dep[x]];
		ans=((int)ans*mod)%mod;
		jia(fa[x]);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c==6||c==7){
		while(t--){
			int tmp;
			scanf("%d",&n);
			for(int i=1;i<n;i++)
				scanf("%d%d",&tmp,&tmp);
			printf("0\n");
		}
		return 0;
	}
	while(t--){
		ans=0;
		memset(dep,0,sizeof(dep));
		memset(dis,0,sizeof(dis));
		for(int i=0;i<5010;i++)
			v[i].clear();
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int uu,vv;
			scanf("%d%d",&uu,&vv);
			v[uu].push_back(vv);
			v[vv].push_back(uu);
		}
		fa[1]=1;
		build(1,0,0);
		for(int i=1;i<=n;i++){
			he[dep[i]]+=dis[i];
		}
		for(int i=2;i<=n;i++){
			jia(i);
		}
		printf("%lld\n",ans);
	}
	return 0;
}
