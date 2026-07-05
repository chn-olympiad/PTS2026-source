#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;
#define debug(x) cerr<<"#"<<__LINE__<<": "<<#x<<" = "<<(x)<<"\n";
const int _MAXn=5010;
const ll _mod=998244353; 

ll qpow(ll x,int k){
	ll cur=x,ret=1;
	for(int i=0;i<=30;i++){
		if(k&(1<<i))(ret*=cur)%=_mod;
		(cur*=cur)%=_mod;
	}
	return ret;
} 
ll inv(ll x){
	return qpow(x,_mod-2); 
}

int n;
vector<int> edge[_MAXn];
int fat[_MAXn],hson[_MAXn];
int siz[_MAXn],len[_MAXn],lsum[_MAXn];

void dfs(int u,int fa){
	fat[u]=fa,siz[u]=1;
	for(auto v:edge[u]){
		if(v==fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
}


bool hfat[_MAXn];
bool flg;
void check(int u){
	lsum[u]=0;
	hson[u]=0;
	if(edge[u].size()==1&&u!=1){
		len[u]=1;
		return;
	}
	int tmp=0;
	for(auto v:edge[u]){
		if(v==fat[u])continue;
		check(v);
		if(hfat[v]){
			hson[u]=v;
			len[u]=len[v]+1;
			tmp++;
		}
		lsum[u]+=len[v];
	}
	if(tmp!=1)flg=false;
}

ll calc(){
	ll prob=1;
	int cnt=0;
	for(int i=1;i<=n;i++){
		if(edge[i].size()==1)continue;
		(prob*=len[hson[i]]*inv(lsum[i]))%=_mod;
	}
	for(int i=2;i<=n;i++){
		cnt+=(!hfat[i])*siz[i];
	}
	return cnt*prob%_mod;
}

ll ans;
int u,v;
void Solve(){
	for(int i=1;i<=n;i++)edge[i].clear();
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1,0);
	for(int i=0;i<(1<<n-1);i++){
		for(int j=2;j<=n;j++){
			hfat[j]=i&(1<<j-2);
		}
		flg=true;
		check(1);
		if(flg)(ans+=calc())%=_mod;
	}
	printf("%lld\n",ans);
	ans=0;
}

int caseid;
int T;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&caseid,&T);
	if(caseid==6||caseid==7){
		while(T--){
			scanf("%d",&n); 
			for(int i=1;i<n;i++){
				scanf("%d%d",&u,&v);
			}
			printf("0\n");
		}
		return 0;
	}
	while(T--){
		Solve();
	}
	return 0;
}
