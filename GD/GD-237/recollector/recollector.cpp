#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=5e3+5,mod=998244353;

bool qqq;

int mi(int o,int p){
	int res=1;
	while(p){
		if(p&1) res*=o,res%=mod;
		o*=o;
		o%=mod;
		p>>=1;
	} 
	return res;
} 

long long n,a[N],f[N][N],g[N][N],h[N],d[N],p[N],siz[N],inv[N],q[N],w[N];
vector<signed> e[N];

void clean(){
	mem(a);
	mem(f);
	mem(g);
	mem(h);
	mem(d);
	mem(p);
	mem(siz);
	mem(inv);
	mem(q);
	mem(w);
	for(int i=0;i<=n+2;i++) e[i].clear();
	n=0;
}

void ad(int &a,int b){
	a+=b;
	if(a>=mod) a-=mod;
} 

void dfs1(int o,int fa){
	siz[o]=1;
	if(e[o].size()==1&&fa){
		g[o][1]=1;
		return;
	}
	for(auto u:e[o]) if(u!=fa) dfs1(u,o);
	mem(h);
	h[0]=1;
	for(auto u:e[o]){
		if(u==fa) continue;
		mem(d);
		for(int i=0;i<=siz[o];i++){
			if(!h[i]) continue;
			for(int j=0;j<=siz[u];j++) if(g[u][j]) ad(d[i+j],h[i]*g[u][j]%mod);
		}
		siz[o]+=siz[u];
		for(int i=0;i<=siz[o];i++) h[i]=d[i];
	}
//	cout<<o<<"   ";
//	cout<<h[1]<<" "<<h[2]<<"ffff\n";
	for(auto u:e[o]){
		if(u==fa) continue;
		for(int i=0;i<=siz[o];i++) d[i]=h[i];
		mem(p);
		int c=0;
		while(!g[u][c]) c++;
		int hh=mi(g[u][c],mod-2);
		for(int i=0;i<=siz[o]-siz[u];i++){
			p[i]=d[i+c]*hh%mod;
			if(!p[i]) continue;
			for(int j=0;j<=siz[u];j++) if(g[u][j]) ad(d[i+j],mod-p[i]*g[u][j]%mod),ad(g[o][j+1],p[i]*inv[i+j]%mod*j%mod*g[u][j]%mod);
		}
//		cout<<u<<"  "<<d[1]<<" "<<d[2]<<"gggg\n";
//		for(int i=0;i<=siz[o]-siz[u];i++) for(int j=0;j<=siz[u];j++) ad(g[o][j+1],p[i]*inv[i+j]%mod*j%mod*g[u][j]%mod);
	}
}

void dfs2(int o,int fa){
	//被当作重边时 
	mem(h);
	mem(q);
	h[0]=1;
	q[0]=1;
	siz[o]=1;
	for(auto u:e[o]){
		if(u==fa) continue;
		mem(d);
		mem(p);
		for(int i=0;i<=siz[o];i++){
			for(int j=0;j<=siz[u];j++) if(g[u][j]){
				if(h[i]) ad(d[i+j],h[i]*g[u][j]%mod);
				ad(p[i+j],(q[i]*i%mod+j*f[o][j+1]%mod*h[i]%mod)*g[u][j]%mod*inv[i+j]%mod);
			}
		}
		siz[o]+=siz[u];
		for(int i=0;i<=siz[o];i++) h[i]=d[i],q[i]=p[i];
	}
//	cout<<o<<"fff\n";
	for(auto u:e[o]){
		if(u==fa) continue;
//		cout<<u<<"bbb\n";
		for(int i=0;i<=siz[o];i++) d[i]=h[i];
		mem(p);
		int c=0;
		while(!g[u][c]) c++;
		int hh=mi(g[u][c],mod-2);
		for(int i=0;i<=siz[o]-siz[u];i++){
			p[i]=d[i+c]*hh%mod;
			if(!p[i]) continue;
			for(int j=0;j<=siz[u];j++) if(g[u][j]) ad(d[i+j],mod-p[i]*g[u][j]%mod);
		}
		for(int i=0;i<=siz[o];i++) d[i]=q[i];
		mem(w);
//		cout<<u<<"bbb\n";
		//p=h  w=q
		int gg=c*f[o][c+1]%mod;
		for(int i=0;i<=siz[o]-siz[u];i++){
//			cout<<c<<" "<<i<<"kkk\n";
			w[i]=(d[i+c]*hh%mod*(i+c)%mod-gg*p[i]%mod+mod)%mod*inv[i]%mod;
			if(!p[i]) continue;
//			cout<<u<<"ccc\n";
			for(int j=0;j<=siz[u];j++) if(g[u][j]) ad(d[i+j],mod-(w[i]*i%mod+j*f[o][j+1]%mod*p[i]%mod)*g[u][j]%mod*inv[i+j]%mod);
//			cout<<u<<"ccc\n";
		}
//		cout<<u<<"bbb\n";
		for(int j=0;j<=siz[u];j++){
			int dd=j*f[o][j+1]%mod;
			for(int i=0;i<=siz[o]-siz[u];i++){
				if(p[i]) ad(f[u][j],p[i]*inv[i+j]%mod*(i+dd)%mod);//,ad(f[u][j],p[i]*inv[i+j]%mod*i%mod);
				if(w[i]) ad(f[u][j],w[i]*inv[i+j]%mod*i%mod);
//				if(u==2&&j==2) cout<<i<<" "<<j<<"  "<<p[i]*inv[i+j]%mod*i%mod*g[u][j]%mod<<"  "<<p[i]<<"gggggggg\n";
			} 
		}
	}
//	cout<<o<<"ggg\n";
	//被当作轻边时 
//	mem(h);
//	mem(q);
//	h[0]=1;
//	for(auto u:e[o]){
//		if(u==fa) continue;
//		mem(d);
//		mem(p);
//		for(int i=0;i<=siz[o]-siz[u];i++) for(int j=0;j<=siz[u];j++){
//			ad(d[i+j],(h[i]*i%mod*inv[i+j]%mod+inv[i+j]*j%mod*f[o][j+1]%mod*q[i]%mod)*g[u][j]%mod);
//			ad(p[i+j],q[i]*g[u][j]%mod);
//		}
//		for(int i=0;i<=siz[o];i++) h[i]=d[i],q[i]=p[i];
//	}
//	for(auto u:e[o]){
//		if(u==fa) continue;
//		for(int i=0;i<=siz[o];i++) d[i]=h[i];
//		mem(p);
//		int c=0;
//		while(!g[u][c]) c++;
//		mem(d);
//		
//		for(int i=0;i<=siz[o]-siz[u];i++){
//			w[i]=(d[i+c]*mi(g[u][c],mod-2)%mod-inv[i+c]*c%mod*f[o][c+1]%mod*p[i]%mod+mod)%mod*(i+c)%mod*inv[i]%mod;
//			p[i]=(d[i+c]*mi(g[u][c],mod-2)%mod-inv[i+c]*c%mod*f[o][c+1]%mod+mod)%mod*(i+c)%mod*inv[i]%mod;
//			for(int j=0;j<=siz[u];j++) ad(d[i+j],mod-(p[i]*i%mod*inv[i+j]%mod+inv[i+j]*j%mod*f[o][j+1]%mod)*g[u][j]%mod);
//		}
//		for(int j=0;j<=siz[u];j++){
//			for(int i=0;i<=siz[o]-siz[u];i++) ad(f[u][j],p[i]*inv[i+j]%mod*i%mod*g[u][j]%mod);
//		}
//	}
	for(auto u:e[o]) if(u!=fa) dfs2(u,o);
}

void solve(){
	cin>>n;
	inv[0]=1;
	for(int i=1;i<=n;i++) inv[i]=mi(i,mod-2);
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs1(1,0);
//	for(int i=0;i<=n;i++) cout<<g[2][i]<<" ";
//	cout<<"\n";
//	cout<<"hhh\n";
//	for(int i=1;i<=n;i++) cout<<i<<"  "<<g[i][1]<<" "<<g[i][2]<<" "<<g[i][3]<<" "<<g[i][4]<<"\n";
//	cout<<g[1][3]*10%mod<<"hhhhh\n";
	dfs2(1,0);
//	for(int i=1;i<=n;i++) cout<<i<<"  "<<f[i][1]<<" "<<f[i][2]<<" "<<f[i][3]<<"\n";
//	cout<<f[2][2]*4%mod<<"dddd\n";
	int ans=0;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(f[i][j]&&g[i][j]) ad(ans,f[i][j]*g[i][j]%mod);
	cout<<ans<<"\n";
} 

bool ppp;

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t>>t;
	while(t--) solve(),clean();
	return 0;
} 



