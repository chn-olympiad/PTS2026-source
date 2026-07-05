//GZ-024
#include<bits/stdc++.h>
#include<chrono>
using namespace std;
using ll=long long;
using db=double;
mt19937 rd(chrono::system_clock::now().time_since_epoch().count());
char *p1,*p2,buf[1<<20];
#define nc() (p1==p2 && (p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)
inline void read(ll &x){
    x=0;
    ll f=1;
    char c=nc();
    while(c<48||c>57){
        if(c=='-') f=-1;
        c=nc();
    }
    while(c>=48&&c<=57){
        x=(x<<3)+(x<<1)+(c^48);
        c=nc();
    }
    x*=f;
}
inline void write(ll x){
    if(x<0) x=-x,putchar('-');
    if(x>9) write(x/10);
    putchar(x%10^48);
}
constexpr ll N=1e5+9; 
ll c,n,m,u,v,s,t,ox,oy,r,f[N][20],dep[N];
vector<ll> G[N];
void dfs(ll cur,ll fa){
	for(auto i:G[cur]){
		if(i==fa) continue;
		f[i][0]=cur;
		for(int j=1;j<=19;j++){
			f[i][j]=f[f[i][j-1]][j-1];
		}
		dep[i]=dep[cur]+1;
		dfs(i,cur);
	}
}
ll lca(ll x,ll y){
	if(dep[x]<dep[y]) swap(x,y);
	ll stp=dep[x]-dep[y];
	for(int i=1;i<=19;i++){
		if(stp>=(1<<i)){
			stp-=(1<<i);
			x=f[x][i];
		}
	}
	if(x==y) return x;
	for(int i=1;i<=19;i++){
		if(f[x][i]!=f[y][i]){
			y=f[y][i];
			x=f[x][i];
		}
	}
	return f[x][0];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
    	cin>>u>>v;
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	dfs(1,0);
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			cout<<0<<"\n";
		}
		else if(ox==0&&oy==1){
			cout<<1<<"\n";
		}
		else if(ox==1&&oy==0){
			cout<<1<<"\n";
		}
		else{
			cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
		}
	}
    return 0;
}
/*
0
3
1 2
2 3
3
1 2 0 0 1
1 1 0 1 1
1 2 1 1 1
*/
