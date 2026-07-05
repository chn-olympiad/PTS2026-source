#include <bits/stdc++.h>
#define MAXN 100005
using ll = long long;
using namespace std;
int n,m;
vector<int> vec[MAXN];
void planA(){
	int cetr = 0;
	for(int i=1;i<=n;i++){
		if(vec[i].size() > vec[cetr].size())cetr = i;
	}
	auto query = [&](int x,int y,int r){
		if(x==cetr){
			if(y==cetr) return r>=1;
			else return r>=2;
		}
		if(x==y)return r>=1;
		if(y==cetr)return r>=2;
		return r>=3;
	};
	while(m--){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		set<int> S = {s}, T = {t};
		if(s!=t){
			if(ox==1){
				S.insert(t);
				S.insert(cetr);
			}
			if(oy==1){
				T.insert(s);
				T.insert(cetr);
			}
		}
		int ans = 0;
		for(int x : S){
			for(int y : T){
				ans += query(x,y,r);
			}
		}
		cout<<ans<<"\n";
	}
}
int fa[MAXN][20];
int dep[MAXN];
void dfs(int x,int f){
	fa[x][0]=f; dep[x] = dep[f]+1;
	for(int i=1;i<20;i++)fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int j : vec[x]){
		if(j==f)continue;
		dfs(j,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;i>=0;i--){
		if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	}
	if(x==y)return x;
	for(int i=19;i>=0;i--){
		if(fa[x][i]!=fa[y][i]) x=fa[x][i], y=fa[y][i];
	}
	return fa[x][0];
}
int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
void planB(){
	dfs(1,0);
	while(m--){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		if(ox==0 && oy==0){
			if(s==t)cout<<1<<"\n";
			else cout<<0<<"\n";
		}else if(ox==0 || oy==0){
			cout<<1<<"\n";
		}else cout<<dis(s,t)<<"\n";
	}
}
int h[MAXN];
void dfsC(int x,int f){
	for(int j : vec[x]){
		if(j==f)continue;
		dfsC(j,x);
		h[x] = max(h[x],h[j]);
	}
	h[x]++;
}
struct rec{
	int mxv,mxc;
	int sev,sec;
}uh[MAXN];
void dfsD(int x,int f,int spr){
	int mxv=0,sev=0,mxc=0,sec=0;
	auto upd = [&](int v,int c){
		if(v>mxv){swap(mxc,sec); swap(mxv,sev); mxv=v; mxc=c;}
		else if(v>sev)sev=v, sec=c;
	};
	upd(spr+1,f);
	for(int j : vec[x]){
		if(j==f)continue;
		upd(h[j]+1,j);
	}
	uh[x] = {mxv,mxc,sev,sec};
	for(int j : vec[x]){
		if(j==f)continue;
		if(h[j]+1 == mxv)dfsD(j,x,sev);
		else dfsD(j,x,mxv);
	}
}
void planC(){
	dfsC(1,0);
	dfsD(1,0,0);
	while(m--){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			if(s==t)cout<<1<<"\n";
			else cout<<0<<"\n";
			continue;
		}
		if(s==t)cout<<0<<"\n";
		else if(uh[s].mxc == t)cout<<1<<"\n";
		else cout<<0<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	cin>>m;
	if(c==1){
		planA();
		return 0;
	}
	if(c==2){
		planB();
		return 0;
	}
	if(c==3 || c==4){
		planC();
		return 0;
	}
	return 0;
}