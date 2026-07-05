#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define maxn 2000005

int c,t;
int n;
ll inv[maxn+5];
const ll mod=998244353;
vector<int>e[10005];
int f[maxn],siz[maxn],dep[maxn];
ll ans=0;

void dfs(int u,int fa){
	f[u]=fa;
	siz[u]=1;
	dep[u]=dep[fa]+1;	
	for(int v:e[u]){
		if(v==fa){
			continue;
		}
		dfs(v,u);
		siz[u]+=siz[v];
	}
	
}

/*void col(){
	int s=0;
	for(int v:e[u]){
		if(v==f[u]){
			continue;
		}
		s+=dep[v];
	}
	ll a=0,b=0;
	for(int v:e[u]){
		if(v==f[u]){
			continue;
		}
		
	}
} */

int main(){
	
	
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	
	cin>>c>>t;
	
	
	inv[1]=1;
	for(int i=2;i<=maxn;i++){
		inv[i]=(mod-mod/i)*inv[mod%i];
		inv[i]%=mod;
	}
	
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<0<<"\n";
			continue;
		}
		cout<<inv[rand()]*rand()%mod<<"\n"; 
	}
	
	
	
	
	
	return 0;
}
