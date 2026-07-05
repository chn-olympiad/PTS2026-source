#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,MOD=998244353;
int power(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=res*x%MOD;
		x=x*x%MOD;
		y>>=1;
	}
	return res;
}
vector<int> G[N];
int n,ans,siz[N],f[N][N],t[N],tt[N],iv[N],cnt;
void dfs(int x,int fa){
	siz[x]=1;
	for(int y:G[x]){
		if(y==fa) continue;
		dfs(y,x);
	}
	t[0]=1;
	for(int y:G[x]){
		if(y==fa) continue;
		for(int i=0;i<=siz[x];i++){
			for(int j=0;j<=siz[y];j++){
				tt[i+j]=(tt[i+j]+t[i]*f[y][j])%MOD;
			}
		}
		siz[x]+=siz[y];
		for(int i=0;i<=siz[x];i++){
			t[i]=tt[i],tt[i]=0;
//			cerr<<t[i]<<' ';
		}
//		cerr<<"|"<<y<<' '<<x<<"\n";
	}
	for(int y:G[x]){
		if(y==fa) continue;
		int fr=0;
		for(int i=0;i<=siz[y];i++) if(f[y][i]) {fr=i;break;}
		int inv=power(f[y][fr],MOD-2);
		for(int i=fr;i<=siz[x];i++){
			int xx=t[i];
//			cerr<<i<<' '<<xx<<' ';
			for(int k=max(0ll,i-siz[y]);k<i-fr;k++) xx=(xx+MOD-tt[k]*f[y][i-k]%MOD)%MOD;
			tt[i-fr]=xx*inv%MOD;
			if(i-fr>siz[x]-siz[y]) break;
		}
//		cerr<<'\n';
		for(int i=0;i<=siz[x];i++){
			t[i]=tt[i],tt[i]=0;
//			cerr<<t[i]<<' ';
		}
//		cerr<<"|"<<y<<' '<<x<<"\n";
		for(int i=0;i<=siz[x]-siz[y];i++){
			for(int j=0;j<=siz[y];j++){
				cnt++;
				int pp=j*iv[i+j]%MOD*t[i]%MOD*f[y][j]%MOD;
				f[x][j+1]=(f[x][j+1]+pp)%MOD;
				ans=(ans+(siz[x]-siz[y]-1)*pp)%MOD;
			}
		}
		for(int i=0;i<=siz[x]-siz[y];i++){
			for(int j=0;j<=siz[y];j++){
				tt[i+j]=(tt[i+j]+t[i]*f[y][j])%MOD;
			}
		}
		for(int i=0;i<=siz[x];i++) t[i]=tt[i],tt[i]=0;
	}
	for(int i=0;i<=siz[x];i++){
		t[i]=0;
	}
	if((G[x].size()==1 && G[x][0]==fa) || G[x].size()==0){
		f[x][1]=1;
	}
//	cerr<<"# "<<x<<'|';
//	for(int i=0;i<=siz[x];i++) cerr<<f[x][i]<<' ';
//	cerr<<'\n';
}
signed main(){
//	system("fc recollector3.out recollector3.ans");
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int Cc,T;scanf("%lld%lld",&Cc,&T);
	for(int i=0;i<N;i++) iv[i]=power(i,MOD-2);
	while(T--){
		scanf("%lld",&n);
		memset(t,0,sizeof(t));
		memset(tt,0,sizeof(tt));
		memset(f,0,sizeof(f));
		for(int i=1;i<=n;i++) G[i].clear();
		for(int i=1;i<n;i++){
			int u,v;scanf("%lld%lld",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		printf("%lld\n",ans);
	}
//	cerr<<cnt<<'\n';
}
//10min
//40min
//100min 64pts
//101min 100pts
