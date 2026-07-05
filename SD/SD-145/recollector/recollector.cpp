#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5005;
const ll md = 998244353;
ll fp(ll x,int p = md-2){
	ll res = 1;
	while(p){
		if(p&1)res = res*x%md;
		x = x*x%md;
		p>>=1; 
	}
	return res;
}
struct E{
	int v,nt;
}e[2*N];
int hd[N],ect = 2,n,T,sz[N],dis[N],mnd[N];
ll ans,f[N][N],g[N],h[N],inv[N];
void add(int u,int v){
	e[ect] = E{v,hd[u]};
	hd[u] = ect++;
}
void dfs(int p,int fa){
	sz[p] = 1;dis[p] = 0;mnd[p] = N;
	int sd = 0,deg = 0;
	for(int i = hd[p];i;i = e[i].nt)
		if(e[i].v!=fa)dfs(e[i].v,p);
	memset(g,0,sizeof(g));
	g[0] = 1;
	for(int i = hd[p],vd;i;i = e[i].nt){
		if(e[i].v==fa)continue;
		deg+=mnd[e[i].v]+1;
		sz[p]+=sz[e[i].v];
		vd = dis[e[i].v]-mnd[e[i].v];
		for(int j = sd;j>=0;j--){
			for(int k = vd;k;k--)
				(g[j+k]+=g[j]*f[e[i].v][k])%=md;
			g[j] = g[j]*f[e[i].v][0]%md; 
		}
		sd+=vd;
		dis[p] = max(dis[p],dis[e[i].v]+1);
		mnd[p] = min(mnd[p],mnd[e[i].v]+1);
	}
	if(dis[p]==0){
		f[p][0] = 1;
		mnd[p] = 0;
		return;
	}
	ll pr,iv;
	for(int i = hd[p],vd,rs;i;i = e[i].nt){
		if(e[i].v==fa)continue;
		vd = dis[e[i].v]-mnd[e[i].v];
		rs = sz[p]-sz[e[i].v]-1;
		sd-=vd;
		memcpy(h,g,8*(sd+1));
//		assert(f[e[i].v][0]);
		iv = fp(f[e[i].v][0]);
		for(int j = 0;j<=sd;j++){
			h[j] = h[j]*iv%md;
			for(int k = 1,ke = min(vd,sd-j);k<=ke;k++)
				(h[j+k]+=md-h[j]*f[e[i].v][k]%md)%=md;
			for(int k = 0;k<=vd;k++){
				pr = inv[j+k+deg]*(k+mnd[e[i].v]+1)%md*h[j]%md*f[e[i].v][k]%md;
				(f[p][k+mnd[e[i].v]+1-mnd[p]]+=pr)%=md;
				(ans+=pr*rs)%=md;
//				if(pr!=1)cerr << p << ' ' << (md+1-pr)*20%md << ' ' << sz[e[i].v] << "\n";
			}
		}
		sd+=vd;
	}
//	cerr << p << ' ' << ans << "\n";
//	for(int i:{0,1,2,3,4,5})cerr << f[p][i]*10%md << " \n"[i==5];
}
int main(){
//	cerr << (3*fp(5)+1+7*fp(4))%md << "\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i = 1;i<=5000;i++)inv[i] = fp(i);
	scanf("%d",&T);
	scanf("%d",&T);
	while(T--){
		memset(hd,0,sizeof(hd));
		memset(f,0,sizeof(f));
		ect = 2;
		ans = 0;
		scanf("%d",&n);
		for(int i = 1,u,v;i<n;i++){
			scanf("%d%d",&u,&v);
			add(u,v);add(v,u);
		}
		dfs(1,0);
		printf("%lld\n",ans); 
	}
	return 0;
}
/*
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
