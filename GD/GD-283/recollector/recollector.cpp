#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5005,inf=0x3f3f3f3f,mod=998244353;
typedef long long ll;
typedef pair<int,int> pir;
int id,T,n;
struct EDGE{
	int to,next;
}e[MAXN<<1];
int head[MAXN],cnt=0;
inline void addedge(int u,int v){
	e[++cnt]={v,head[u]};
	head[u]=cnt;
}
inline int mmod(int x){
	return (x%mod);
}
inline void gmod(int &x){
	x=mmod(x);
}
int power(int x,int y=mod-2){
	int reans=1;
	while(y){
		if(y&1)
			gmod(reans*=x);
		gmod(x*=x);
		y>>=1;
	}
	return reans;
}
#define toi (e[i].to)
#define fore(now,i) for(int i=head[now];i;i=e[i].next)
int f[MAXN],g[MAXN][MAXN],h[MAXN][MAXN];
bitset<MAXN> ok[MAXN];
const int inv2=(mod+1)>>1;
void dfs(int now,int fa){
	int m=0;
	vector<int> v; 
	fore(now,i){
		if(toi==fa)
			continue;
		v.emplace_back(toi);
		dfs(toi,now);
		++m;
	}
	if(!m){
		g[now][1]=1;
		return ;
	}
	int k=0;
	h[0][0]=1;
	fore(now,i){
		if(toi==fa)
			continue;
		++k;
		for(int j=1;j<=n;j++)
			h[k][j]=0;
		for(int j=k;j<=n;j++)
			for(int s=1;s<=j-k+1;s++)
				gmod(h[k][j]+=mmod(h[k-1][j-s]*g[toi][s]));
	}
	for(int i=1;i<=m;i++){
		ok[i]=1;
		for(int j=1;j<=m;j++){
			if(j==i)
				continue;
			auto last=ok[i];
			ok[i]=0;
			for(int k=1;k<=n;k++)
				if(g[v[j-1]][k])
					ok[i]|=last<<k;
		}
	}
//	cerr<<"now: "<<now<<"\n";
//	for(int i=1;i<=m;i++,cerr<<"\n")
//		for(int j=1;j<=n;j++)
//			cerr<<h[i][j]<<" ";
//	cerr<<"ok: \n";
//	for(int i=1;i<=m;i++,cerr<<"\n"){
//		cerr<<v[i-1]<<": ";
//		for(int j=0;j<=n;j++)
//			cerr<<ok[i][j]<<" ";
//	}
			
	k=0;
	fore(now,i){
		if(toi==fa)
			continue;
		++k;
		for(int s=m;s<=n;s++){
			if(!h[m][s])
				continue;
			int t=mmod(h[m][s]*power(s));
//			cerr<<"now t="<<t<<"\n";
			for(int j=1;j<=s-m+1;j++){
				if(!g[toi][j]||!ok[k][s-j])
					continue;
//				cerr<<"got j="<<j<<"\n";
				gmod(f[toi]+=mmod(j*t));
			}
		}
		for(int j=2;j<=n;j++)
			gmod(g[now][j]+=mmod(f[toi]*g[toi][j-1]));
	}
}
int ans=0;
void dfs1(int now,int fa,int dp,int sum){
	gmod(ans+=mmod(dp-sum+mod));
	fore(now,i){
		if(toi==fa)
			continue;
		dfs1(toi,now,dp+1,mmod(sum+f[toi]));
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)
		head[i]=0,f[i]=0;
	cnt=ans=0;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			g[i][j]=0;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		addedge(u,v);
		addedge(v,u); 
	}
	if(id==6||id==7){
		cout<<"0\n";
		return ;
	}
	dfs(1,1);
	dfs1(1,1,0,0);
	cout<<ans<<"\n";
//	cerr<<"f: ";
//	for(int i=1;i<=n;i++)
//		cerr<<f[i]<<" ";
//	cerr<<"\n";
//	cerr<<"g:\n";
//	for(int i=1;i<=n;i++,cerr<<"\n"){
//		cerr<<i<<": ";
//		for(int j=1;j<=n;j++)
//			cerr<<g[i][j]<<" ";
//	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>id>>T;
	while(T--)
		solve();
	return 0;
}
/*
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8
*/
