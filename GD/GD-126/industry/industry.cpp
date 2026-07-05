#include<bits/stdc++.h>
#define int long long
using namespace std;
struct sol1{
	static const int N=1e5+5;
	int n,q,rt;
	vector<int> e[N];
	int ca(int x,int y){
		if(x==y) return 1;
		if(x==rt) return 2;
		if(y==rt) return 2;
		return 3;
	}
	void mian(){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		for(int i=1;i<=n;i++){
			if((int)e[i].size()==n-1) rt=i;
		}
		cin>>q;
		while(q--){
			int s,t,ox,oy,r;
			int ans=0;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> x,y,pt;
			
			if(s==t) pt={s};
			else if(s==rt||t==rt) pt={s^t^rt,rt};
			else pt={s,t,rt};
			
			if(ox==0) x={s};
			else x=pt;
			
			if(oy==0) y={t};
			else y=pt;
			
			for(int i:x){
				for(int j:y){
					if(ca(i,j)<=r) ans++;
				}
			}
			cout<<ans<<"\n";
		}
	}
}t;
struct sol2{
	static const int N=1e5+5;
	int n,q;
	vector<int> e[N];
	int fr[N][20],dep[N];
	void dfs0(int u,int fa){
		fr[u][0]=fa;
		dep[u]=dep[fa]+1;
		for(int v:e[u]){
			if(v==fa) continue;
			dfs0(v,u);
		}
	}
	int lca(int x,int y){
		if(dep[x]<dep[y]) swap(x,y);
		for(int j=16;j>=0;j--){
			int u=fr[x][j];
			if(dep[u]>=dep[y]) x=u;
		}
		if(x==y) return x;
		for(int j=16;j>=0;j--){
			int u=fr[x][j],v=fr[y][j];
			if(u!=v) x=u,y=v;
		}
		return fr[x][0];
	}
	int dis(int x,int y){
		int w=lca(x,y);
		return dep[x]+dep[y]-dep[w]-dep[fr[w][0]];
	}
	int in_path(int x,int y,int s){
		int w=lca(x,y);
		if(lca(x,s)==s&&lca(y,s)==w) return 1;
		if(lca(y,s)==s&&lca(x,s)==w) return 1;
		return 0;
	}
	void mian(){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs0(1,0);
		for(int j=1;j<=16;j++){
			for(int i=1;i<=n;i++){
				fr[i][j]=fr[fr[i][j-1]][j-1];
			}
		}
		cin>>q;
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t) cout<<"1\n";
				else cout<<"0\n";
			}
			if(ox==0&&oy==1){
				cout<<"1\n";
			}
			if(ox==1&&oy==0){
				cout<<"1\n";
			}
			if(ox==1&&oy==1){
				cout<<dis(s,t)<<"\n";
			}
		}
	}
};
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int cs;
	cin>>cs;
	if(0<=cs&&cs<=1){
		sol1 t{};
		t.mian();
	}
	else{
		sol2 t{};
		t.mian();
	}
}
