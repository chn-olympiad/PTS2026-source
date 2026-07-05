#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5;
const int p=998244353;
int qp(int x,int y){
	int ans=1;
	while(y){
		if(y&1) ans=ans*x%p;
		x=x*x%p;
		y>>=1;
	}
	return ans;
}
int inv(int x){
	return qp(x,p-2);
}
int finv[N];
int n,ans;
vector<int> e[N];
int h[N],sz[N],sh[N];
int f[N][N];
int sum[N],tp[N],rsum[N];
void cl(){
	memset(f,0,sizeof(f));
	memset(h,0,sizeof(h));
	memset(sz,0,sizeof(sz));
	memset(sh,0,sizeof(sh));
	for(int i=0;i<N;i++){
		e[i].clear();
	}
	n=ans=0;
}
void add(int &x,int y){
	x=(x+y)%p;
	if(x<0) x+=p;
}
void init(){
	finv[0]=finv[1]=1;
	for(int i=2;i<N;i++){
		finv[i]=finv[p%i]*(p-p/i)%p;
	}
}
void dfs0(int u,int fa){
	h[u]=1;
	sz[u]=1;
	for(int v:e[u]){
		if(v==fa) continue;
		dfs0(v,u);
		h[u]=max(h[u],h[v]+1);
		sh[u]+=h[v];
		sz[u]+=sz[v];
	}
}
void dfs1(int u,int fa){
//	cerr<<u<<" "<<fa<<"\n";
	for(int v:e[u]){
		if(v==fa) continue;
		dfs1(v,u);
	}
//	cerr<<u<<" ----------------------------------\n";
	ans+=sz[u]-1;
	memset(sum,0,sizeof(sum));
	sum[0]=1;
	for(int v:e[u]){
		if(v==fa) continue;
//		cerr<<v<<"*******************\n";
		for(int j=sh[u]-h[v];j>=0;j--){
			for(int k=1;k<=h[v];k++){
				add(tp[j+k],sum[j]*f[v][k]);
//				cerr<<j<<" "<<k<<" "<<sum[j]<<" "<<f[v][k]<<"\n";
			}
		}
		memcpy(sum,tp,sizeof(tp));
		memset(tp,0,sizeof(tp));
	}
/*	for(int j=0;j<=sh[u];j++){
		cerr<<sum[j]<<" ";
	}
	cerr<<"\n";*/
	memcpy(rsum,sum,sizeof(sum));
	for(int v:e[u]){
		if(v==fa) continue;
//		cerr<<v<<" ******************\n";
		memcpy(sum,rsum,sizeof(sum));
		for(int j=sh[u];j>=h[v];j--){
			if(sum[j]==0) continue;
			int d=sum[j]*inv(f[v][h[v]])%p;
			add(tp[j-h[v]],d);
//			cerr<<j<<" "<<d<<"\n";
			for(int k=1;k<=h[v];k++){
				add(sum[j-h[v]+k],-d*f[v][k]);
			}
		}
		memcpy(sum,tp,sizeof(tp));
		memset(tp,0,sizeof(tp));
/*		cerr<<"fs:\n";
		for(int j=1;j<=n;j++){
			cerr<<f[v][j]<<" ";
		}
		cerr<<"\n";
		cerr<<"sum:\n";
		for(int j=0;j<=n;j++){
			cerr<<sum[j]<<" ";
		}
		cerr<<"\n";*/
		for(int j=1;j<=h[v];j++){
			for(int k=0;k<=sh[u]-h[v];k++){
				int P=f[v][j]*j%p*finv[j+k]%p*sum[k]%p;
				add(f[u][j+1],P);
				add(ans,-P*sz[v]);
//				cerr<<"de ans:"<<j<<" "<<k<<" "<<P<<" "<<sz[v]<<"\n";
			}
		}
	}
	if((int)e[u].size()==1) f[u][1]=1;
}
void sol(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs0(1,0);
	dfs1(1,0);
/*	cerr<<"f ------------\n";
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			cerr<<f[i][j]<<" ";
		}
		cerr<<"\n";
	}*/
	cout<<ans<<"\n";
	cl();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	init();
//	cerr<<(4*finv[3]%p)<<"\n";
	int cs,ct;
	cin>>cs>>ct;
	while(ct--){
		sol();
	}
}
