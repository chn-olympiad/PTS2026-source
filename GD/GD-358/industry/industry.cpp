#include<bits/stdc++.h>
using namespace std;
template<typename T>
inline void read(T &x){
	x=0;
	int f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	x*=f;
	return;
}
template<typename T>
inline void write(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
typedef long long ll;
typedef pair<int,int> PII;
const int N=1e5+5;
const int M=13;
const int K=21;
int ca,n,m,s,t,ox,oy,r,u,v,px[N],py[N],dep[N],fa[N][K],rk[M][M];
vector<int> G[N];
void dfs(int u,int f){
	fa[u][0]=f;
	dep[u]=dep[f]+1;
	for(int i=1;i<=20;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==f) continue;
		dfs(v,u);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	if(x==y) return x;
	for(int i=20;i>=0;i--)
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	return fa[x][0];
}
vector<int> f[M][M];
vector<vector<int> > vc;
void calc(int u,int fa,int rt){
	if(u!=rt&&G[u].size()==1) return (void)(f[rt][u].emplace_back(0));
	vc.clear();
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa) continue;
		calc(v,u,rt);
		vc.emplace_back(f[rt][v]);
	}
	sort(vc.begin(),vc.end());
	reverse(vc.begin(),vc.end());
	for(int i=0;i<vc.size();i++)
		for(int j=0;j<vc[i].size();j++)
			f[rt][u].emplace_back(vc[i][j]+1);
}
void solve(){
	read(n);
	for(int i=1;i<n;i++){
		read(u),read(v);
		G[u].emplace_back(v);
		G[v].emplace_back(u);
	}
	dfs(1,0);
	if(ca<=1){
		int rt=1;
		for(int i=2;i<=n;i++)
			if(G[i].size()>G[rt].size()) rt=i;
		read(m);
		while(m--){
			read(s);read(t);read(ox);read(oy);read(r);
			int kx=0,ky=0,tp=lca(s,t);
			if(!ox) px[++kx]=s;
			else{
				u=s;
				while(u!=tp) px[++kx]=u,u=fa[u][0];
				u=t;
				while(u!=tp) px[++kx]=u,u=fa[u][0];
				px[++kx]=u;
			}
			if(!oy) py[++ky]=t;
			else{
				u=s;
				while(u!=tp) py[++ky]=u,u=fa[u][0];
				u=t;
				while(u!=tp) py[++ky]=u,u=fa[u][0];
				py[++ky]=u;
			}
			int ans=0;
			for(int i=1;i<=kx;i++)
				for(int j=1;j<=ky;j++){
					int x=px[i],y=py[j],rk=0;
					if(x==rt) rk=1+(x!=y);
					else rk=1+(x!=y)+(x!=y&&rt!=y);
					if(rk<=r) ++ans;
				}
			write(ans);
			putchar('\n');
		}
	}
	else if(ca<=2){
		read(m);
		while(m--){
			read(s);read(t);read(ox);read(oy);read(r);
			int tp=lca(s,t),ans=0;
			if(ox+oy==0) ans=(s==t);
			else if(ox+oy==1) ans=1;
			else ans=dep[s]+dep[t]-2*dep[tp]+1;  
			write(ans);
			putchar('\n');
		}
	}
	else if(5<=ca&&ca<=8){
		for(int i=1;i<=n;i++) calc(i,0,i);
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++){
				rk[i][j]=1;
				for(int k=1;k<=n;k++) rk[i][j]+=(f[i][k]>f[i][j]);
			}
		read(m);
		while(m--){
			read(s);read(t);read(ox);read(oy);read(r);
			write(rk[s][t]<=r);
			putchar('\n');
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=1,T=1;
	read(ca);
	while(T--) solve();
	return 0;
}
