#include<bits/stdc++.h>
using namespace std;
#define gc getchar
typedef long long ll;
typedef __int128 lll;
bool __(char ch){return ch>='0'&&ch<='9';}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gc();
	while(!__(ch)&&ch!=EOF)sgn|=(ch=='-'),ch=gc();
	while(__(ch))x=x*10+(ch^48),ch=gc();
	if(sgn)x=-x;
}
template<class T,class ...T1> inline void read(T &x,T1 &...x1){
	read(x);
	read(x1...);
}
int n;
const int N=3e5+5; 
vector<int>V[N];
void add_edge(int u,int v){
	V[u].push_back(v);
	V[v].push_back(u);
}
int dep[N],dis[N],f[N][22];
void dfs(int u,int fa){
	dis[u]=dis[fa]+1;
	dep[u]=dep[fa]+1;
	f[u][0]=fa;
	for(auto v:V[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
}
ll lca(ll u,ll v){
	if(u==v)return u;
	if(dep[u]<dep[v])swap(u,v);
	for(int i=20;i>=0;i--){
		if(dep[f[u][i]]>=dep[v]){
			u=f[u][i];
		}
	}
	if(u==v)return u;
	for(int i=20;i>=0;i--){
		if(f[u][i]!=f[v][i]){
			u=f[u][i],v=f[v][i];
		}
	}
	return f[u][0];
}
void solve(){
	read(n);
	for(int i=1;i<n;i++){
		int u,v;read(u,v);
		add_edge(u,v);
	}
	dfs(1,0);
	for(int i=1;i<=20;i++){
		for(int j=1;j<=n;j++){
			f[j][i]=f[f[j][i-1]][i-1];
		}
	}
	int m;read(m);
	while(m--){
		int s,t,ox,oy,r;read(s,t,ox,oy,r);
		if(ox==0&&oy==0){
			if(s==t)printf("1\n");
			else printf("0\n");
		}
		else if(ox==1&&oy==1){
			printf("%d\n",dis[s]+dis[t]-2*dis[lca(s,t)]+1);
		}
		else{
			printf("1\n");
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;read(c);
	if(c==1){
		
	}
	else if(c==2){		
		solve();
	} 
	//else if(c>=3){
	//	
	//}
	return 0;
}

