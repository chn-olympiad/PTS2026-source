#include<bits/stdc++.h>
using namespace std;
template<typename T> void read(T &x){
	T w=1;
	x=0;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') w=-1;
		c=getchar();
	}
	while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=getchar();
	x*=w;
}
template<typename T> void write(T x){
	if(x<0) putchar('-'),x=(~x)+1;
	if(x>9) write(x/10);
	putchar(x%10^48);
}
//bool b1;
//#define int long long
//typedef long long int;
const int N=5e3+10,mod=998244353;
int f[N][N],g[N],ff[N];
int inv[N];
int n,siz[N];
int mxd[N];
vector<int>vt[N];
void dfs(int u,int fa){
	bool fl=0;
	mxd[u]=1;
	siz[u]=1;
	int sons=0;
	for(int v : vt[u]){
		if(v==fa) continue;
		fl=1;
		sons++;
		dfs(v,u);
	}
	if(!fl){
		f[u][1]=1;
		return ;
	}
	vector<int>pre[sons+5],suc[sons+5],now,now1;
	int cnt=0,cnt1=0;
	pre[0].resize(1);
	now.resize(sons+5),now1.resize(sons+5);
	pre[0][0]=1;
	now[0]=0;
	for(int i=0;i<(int)vt[u].size();++i){
		int v=vt[u][i];
		if(v==fa) continue;
		cnt++;
		now[cnt]=now[cnt-1]+mxd[v];
		pre[cnt].resize(now[cnt]+5);
		for(int j=now[cnt];j>=1;j--){
			pre[cnt][j]=0;
			for(int k=min(j,mxd[v]);k>=max(j-now[cnt-1],(int)1);k--){
				pre[cnt][j]=(pre[cnt][j]+1ll*pre[cnt-1][j-k]*f[v][k]%mod)%mod;
			}
		}
		siz[u]+=siz[v];
		mxd[u]=max(mxd[u],mxd[v]+1);
	}
	suc[0].resize(1);
	suc[0][0]=1;
	now1[0]=0;
	for(int i=vt[u].size()-1;i>=0;i--){
		int v=vt[u][i];
		if(v==fa) continue;
		cnt1++;
		now1[cnt1]=now1[cnt1-1]+mxd[v];
		suc[cnt1].resize(now1[cnt1]+5);
		for(int j=now1[cnt1];j>=1;j--){
			suc[cnt1][j]=0;
			for(int k=min(j,mxd[v]);k>=max(j-now1[cnt1-1],(int)1);k--){
				suc[cnt1][j]=(suc[cnt1][j]+1ll*suc[cnt1-1][j-k]*f[v][k]%mod)%mod;
			}
		}
	}
//	for(int i=0;i<=now[cnt1];++i) cout<<suc[1][i]<<" ";
//	cout<<"\n\n";
	cnt=0,cnt1=sons+1;
	for(int i=0;i<(int)vt[u].size();++i){
		int v=vt[u][i];
		if(v==fa) continue;
		cnt++,cnt1--;
		g[u]=(g[u]+g[v])%mod;
		for(int j=0;j<=now[cnt-1];++j){
			for(int k=0;k<=now1[cnt1-1];++k){
				ff[j+k]=(ff[j+k]+1ll*pre[cnt-1][j]*suc[cnt1-1][k]%mod)%mod;
			}
		}
		for(int j=0;j<=now[cnt-1]+now1[cnt1-1];++j){
			for(int k=1;k<=mxd[v];++k){
				g[u]=(g[u]+1ll*f[v][k]*k%mod*inv[j+k]%mod*(siz[u]-siz[v]-1)%mod*ff[j]%mod)%mod;
				f[u][k+1]=(f[u][k+1]+1ll*f[v][k]*k%mod*inv[j+k]%mod*ff[j]%mod)%mod;
			}
		}
		for(int j=0;j<=now[cnt-1]+now1[cnt1-1];++j){
//			cout<<ff[j]<<" ";
			ff[j]=0;
		}
//		cout<<"\n";
	}
//	cout<<"\n---\n";
}
void solve(){
	read(n);
	for(int i=1;i<n;++i){
		int x,y;
		read(x),read(y);
		vt[x].emplace_back(y),vt[y].emplace_back(x);
	}
	dfs(1,0);
	write((g[1]+mod)%mod);
	putchar('\n');
	for(int i=1;i<=n;++i){
		vt[i].clear();
		g[i]=0;
		for(int j=1;j<=mxd[i];++j) f[i][j]=0;
	}
}
//bool b2;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	inv[0]=inv[1]=1;
	for(int i=2;i<=5000;++i) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	read(c),read(T);
	while(T--) solve();
//	cout<<fabs(&b1-&b2)/1048576.0<<"MB\n";
	return 0;
}
