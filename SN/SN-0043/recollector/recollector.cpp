#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5010;
const int modd=998244353;
int sid,T,n,x,y,ans,dp[maxn][maxn],g[maxn],f[maxn],sz[maxn],inv[maxn],mx[maxn],val,st[maxn],tp,h[maxn];
vector<int>tu[maxn];
inline int kuai(int q,int w){
	int zhi=1;
	while(w){
		if(w&1){
			zhi=zhi*q%modd;
		}
		q=q*q%modd;
		w=w>>1;
	}
	return zhi;
}
inline int cmp(int q,int w){
	return mx[q]<mx[w];
}
inline void dfs(int q,int w){
	for(int i=0;i<=n;i++){
		dp[q][i]=0;
	}
	if(tu[q].size()==(w!=0)){
		sz[q]=1;
		dp[q][1]=1;
		mx[q]=1;
		return;
	}
	sz[q]=0;
	mx[q]=0;
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		dfs(tu[q][i],q);
	}
	tp=0;
	for(int i=0;i<tu[q].size();i++){
		if(tu[q][i]==w){
			continue;
		}
		st[++tp]=tu[q][i];
	}
	tu[q].clear();
	for(int i=1;i<=tp;i++){
		tu[q].push_back(st[i]);
	}
	sort(tu[q].begin(),tu[q].end(),cmp);
	for(int i=0;i<=n;i++){
		f[i]=0;
	}
	f[0]=1;
	for(int k=0;k<tu[q].size()-1;k++){
		if(tu[q][k]==w){
			continue;
		}
		for(int i=0;i<=mx[q];i++){
			g[i]=f[i];
			f[i]=0;
		}
		for(int i=0;i<=mx[q];i++){
			for(int j=1;j<=mx[tu[q][k]];j++){
				f[i+j]=(f[i+j]+g[i]*dp[tu[q][k]][j])%modd;
			}
		}
		sz[q]+=sz[tu[q][k]];
		mx[q]+=mx[tu[q][k]];
	}
	for(int i=0;i<=mx[q];i++){
		for(int j=1;j<=mx[tu[q].back()];j++){
			val=f[i]*dp[tu[q].back()][j]%modd*inv[i+j]%modd*j%modd;
//			if(val)cerr<<q<<' '<<tu[q].back()<<' '<<i<<' '<<j<<' '<<f[i]<<' '<<dp[tu[q].back()][j]<<' '<<inv[i+j]<<'\n';
			dp[q][j]=(dp[q][j]+val)%modd;
			ans=(ans+val*sz[q])%modd;
		}
	}
	for(int i=0;i<=mx[q];i++){
		g[i]=f[i];
		f[i]=0;
	}
	for(int i=0;i<=mx[q];i++){
		for(int j=1;j<=mx[tu[q].back()];j++){
			f[i+j]=(f[i+j]+g[i]*dp[tu[q].back()][j])%modd;
		}
	}
	sz[q]+=sz[tu[q].back()];
	mx[q]+=mx[tu[q].back()];
	for(int k=0;k<tu[q].size()-1;k++){
		for(int i=0;i<=mx[q];i++){
			g[i]=0;
			h[i]=f[i];
		}
		tp=0;
		for(int i=1;i<=mx[tu[q][k]];i++){
			if(dp[tu[q][k]][i]){
				st[++tp]=i;
			}
		}
		int ni=kuai(dp[tu[q][k]][st[tp]],modd-2);
		for(int i=mx[q]-mx[tu[q][k]];i>=0;i--){
			g[i]=h[i+st[tp]]*ni%modd;
			for(int j=1;j<=tp;j++){
				h[i+st[j]]=(h[i+st[j]]-g[i]*dp[tu[q][k]][st[j]]%modd+modd)%modd;
			}
		}
		for(int i=0;i<=mx[q]-mx[tu[q][k]];i++){
			g[i]=g[i]<0?g[i]+modd:g[i];
			for(int j=1;j<=mx[tu[q][k]];j++){
				val=g[i]*dp[tu[q][k]][j]%modd*inv[i+j]%modd*j%modd;
//				if(val)cerr<<q<<' '<<tu[q][k]<<' '<<i<<' '<<j<<' '<<g[i]<<' '<<dp[tu[q][k]][j]<<' '<<inv[i+j]<<'\n';
				dp[q][j]=(dp[q][j]+val)%modd;
				ans=(ans+val*(sz[q]-sz[tu[q][k]]+modd))%modd;
			}
		}
	}
	sz[q]++;
	mx[q]++;
	for(int i=mx[q];i>=1;i--){
		dp[q][i]=dp[q][i-1];
//		cerr<<q<<' '<<i<<":"<<dp[q][i]<<'\n';
	}
	while(!dp[q][mx[q]]){
		mx[q]--;
	}
	dp[q][0]=0;
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	for(int i=1;i<=5000;i++){
		inv[i]=kuai(i,modd-2);
	}
	cin>>sid>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			tu[x].push_back(y);
			tu[y].push_back(x);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++){
			vector<int>().swap(tu[i]);
		}
	}
	return 0;
}
