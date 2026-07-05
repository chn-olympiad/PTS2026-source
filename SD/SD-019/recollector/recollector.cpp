#include <bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
const int N=5e3+5,mod=998244353;
using namespace std;
int n;
vector<int> ee[N],e[N]; 

inline int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=1ll*res*a%mod;
		a=1ll*a*a%mod;
		b>>=1;
	}
	return res;
}
inline int inv(int x){
	return qpow(x,mod-2);
}

int a[N][N]; //点编号，长度=概率 
int b[N]; //点为重概率 
int c[N];
void ddfs(int u,int pre){
	for(int v:ee[u]){
		if(v==pre) continue;
		e[u].push_back(v);
		ddfs(v,u);
	}
}
void Dfs(int u,int k){
	if(k==(int)e[u].size()){
		int x=0,y=1;
		for(int i=0;i<k;i++)
			x+=c[i],y=1ll*y*a[e[u][i]][c[i]]%mod;
		for(int i=0;i<k;i++)
			b[e[u][i]]=(0ll+b[e[u][i]]+1ll*y*c[i]%mod*inv(x)%mod)%mod; 
		return ;
	}
	for(int i=1;i<=n;i++){
		if(a[e[u][k]][i]) c[k]=i,Dfs(u,k+1);
	}
}
void dfs(int u){
	if((int)e[u].size()==0){
		a[u][1]=1;
		return ;
	}
	for(int v:e[u]) dfs(v);
	Dfs(u,0); //合并 
	for(int v:e[u]){
		for(int i=1;i<=n;i++)
			a[u][i]=0ll+a[u][i]+1ll*a[v][i-1]*b[v]%mod;
	}
}
int sum=1,hea[N],ans=0;
void upd(int u,int cnt){
	if(!hea[u]&&u!=1) cnt++;
	ans=(0ll+ans+1ll*cnt*sum%mod)%mod;
	for(int v:e[u]){
		upd(v,cnt);
	}
}
void calc(int u){
	if(u>n){
		upd(1,0);
		return;
	}
	if(!(int)e[u].size()) calc(u+1);
	for(int v:e[u]){
		int tmp=sum;
		hea[v]=1;
		sum=1ll*sum*b[v]%mod;
		calc(u+1);
		sum=tmp,hea[v]=0;
	}
}

int main(){
	cin.tie(0)->sync_with_stdio(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		memset(a,0,sizeof(a)),memset(b,0,sizeof(b)),memset(hea,0,sizeof(hea));
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++) ee[i].clear(),e[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			ee[u].push_back(v),ee[v].push_back(u);
		}
		ddfs(1,0);
		dfs(1);
		calc(1);
		cout<<ans<<'\n';
	}
	return 0;
}
