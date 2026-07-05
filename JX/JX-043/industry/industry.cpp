#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int u[N],v[N],d[N];
vector<int> g[N];
int grand[N][22],depth[N];
int n;
void dfs(int now,int lst){
	for(int nxt:g[now]){
		if(nxt==lst) continue;
		depth[nxt]=depth[now]+1;
		grand[nxt][0]=now;
		dfs(nxt,now);
	}
}
void init(){
	for(int j=1;j<=20;j++){
		for(int i=1;i<=n;i++){
			grand[i][j]=grand[grand[i][j-1]][j-1];
		}
	}
}
int lca(int u,int v);
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	if(c==1){
		cin>>n;
		int h=0;
		for(int i=1;i<n;i++){
			cin>>u[i]>>v[i];
			d[u[i]]++,d[v[i]]++;
		}
		for(int i=1;i<=n;i++) if(d[i]>d[h]) h=i;
		
		int Q;
		cin>>Q;
		while(Q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			int ans=3;
			if(t==s) ans=1;
			if(t==h) ans=2;
			if(s==h){
				ans=(t==s ? 1 : 2);
			}
			cout<<(ans<=r)<<"\n";
		}
	}
	
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u[i]>>v[i];
		g[u[i]].push_back(v[i]);
		g[v[i]].push_back(u[i]);
	}
	depth[1]=1;
	dfs(1,-1);
	init();
	int Q;
	cin>>Q;
	while(Q--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0 and oy==0){
			cout<<1<<"\n";
			continue;
		} 
		int l=lca(s,t);
		int len=depth[s]+depth[t]-2*depth[l]+1;
		if(ox==0){
			cout<<len<<"\n";
			continue;
		}
		if(oy==0){
			cout<<len<<"\n";
			continue;
		}
		cout<<(len*len)<<"\n";
	}
} 
int lca(int u,int v){
	if(depth[u]<depth[v]) swap(u,v);
	for(int i=20;i>=0;i--){
		if(depth[grand[u][i]]>=depth[v]) u=grand[u][i];
	}
	if(u==v) return u;
	for(int i=20;i>=0;i--){
		if(grand[u][i]==grand[v][i]) continue;
		u=grand[u][i];
		v=grand[v][i];
	}
	return grand[u][0];
}
//bu hui
