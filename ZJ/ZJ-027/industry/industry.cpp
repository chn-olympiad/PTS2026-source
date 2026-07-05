#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e5+10;
mt19937 rnd(367663'495469'571247ll);
int n,a[N],ans;
vector<int> e[N];

int dep[N],s[N][20];
inline void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	s[u][0]=fa;
	for(int v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
	return;
}
inline void init(){
	for(int i=1;i<=18;++i)
		for(int j=1;j<=n;++j)
			s[j][i]=s[s[j][i-1]][i-1];
	return;
}
inline int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=18;i>=0;--i){
		int f=s[x][i];
		if(dep[f]>=dep[y]) x=f;
	}
	if(x==y) return x;
	for(int i=18;i>=0;--i){
		int f1=s[x][i],f2=s[y][i];
		if(f1!=f2) x=f1,y=f2;
	}
	return s[x][0];
}
inline int dis(int x,int y){
	return dep[x]+dep[y]-dep[lca(x,y)]*2+1;
}

vector<int> vd1;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int C;
	cin>>C>>n;
	for(int i=1;i<n;++i){
		int x,y;
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs(1,0);
	init();
	
	if(C==1){
		int cen=0;
		for(int i=1;i<=n;++i){
			if(e[i].size()>1) cen=i;
		}
		int Q;cin>>Q;
		for(int cq=1;cq<=Q;++cq){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<1<<'\n';
			}else if(!ox&&!oy){
				if(t==cen||s==cen) cout<<(2<=r)<<'\n';
				else cout<<(3<=r)<<'\n';
			}else if(ox&&oy){
				if(t==cen||s==cen) cout<<2+(2<=r)*2<<'\n';
				else cout<<3+(2<=r)*4+(3<=r)*2<<'\n';
			}else{
				if(t==cen||s==cen) cout<<(2<=r)+1<<'\n';
				else cout<<(3<=r)+(2<=r)+1<<'\n';
			}
		}
		return 0;
	}
	
	int Q;cin>>Q;
	for(int cq=1;cq<=Q;++cq){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			if(!ox&&!oy) cout<<(s==t)<<'\n';
			else if(ox&&oy) cout<<dis(s,t)<<'\n';
			else cout<<1<<'\n';
			continue;
		}
		if(n<=10){

		}
	}
	return 0;
}
/*
g++ industry.cpp -o industry -std=gnu++14 -O2 -Wall -Wextra -fsanitize=address,undefined
*/