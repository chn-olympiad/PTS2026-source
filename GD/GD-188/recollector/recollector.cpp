#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int C,T,n;
vector<int> g[5010];
int f[5010][5010],sze[5010],dep[5010],ans,h[5010][5010],p[5010][5010],d[5010],num[5010];
int ksm(int a,int b){
	int res=1ll;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void calc(int u,int fa,int op,int dep){
	for(auto v:g[u]){
		if(v==fa) continue;
		if(g[v].size()==1) num[dep+1]=(num[dep+1]+op*d[v])%mod;
		calc(v,u,op*d[v]%mod,dep+1);
	}
}
void dfs(int u,int fa){
	sze[u]=1;
	if(fa&&g[u].size()==1) f[u][1]=1,dep[u]=1;
	else{
		dep[u]=0;
		for(auto v:g[u]){
			if(v==fa) continue;
			dfs(v,u);
			sze[u]+=sze[v];
			dep[u]=max(dep[u],dep[v]+1);
		}
		for(int i=0;i<=sze[u];i++){
			int cnt=0;
			h[0][i]=0;
			for(auto v:g[u]){
				if(v==fa) continue;
				cnt++;
				h[cnt][i]=0;
				p[cnt][i]=0;
			}
			p[cnt+1][i]=0;
		}
		h[0][0]=1;
		int cnt=0;
		for(auto v:g[u]){
			if(v==fa) continue;
			cnt++;
			for(int i=1;i<=dep[v];i++){
				for(int j=sze[u];j>=i;j--){
					h[cnt][j]=(h[cnt-1][j-i]*f[v][i]%mod+h[cnt][j])%mod;
				}
			}
		}
		bool flag=false;
		if(cnt==1) flag=true;
		p[cnt+1][0]=1;
		for(int o=g[u].size()-1;o>=0;o--){
			int v=g[u][o];
			if(v==fa) continue;
			for(int i=1;i<=dep[v];i++){
				for(int j=sze[u];j>=i;j--){
					p[cnt][j]=(p[cnt+1][j-i]*f[v][i]%mod+p[cnt][j])%mod;
				}
			}
			cnt--;
		}
		for(auto v:g[u]){
			if(v==fa) continue;
			cnt++;
//			for(int i=0;i<=dep[v];i++) num[i]=0;
//			calc(v,u,1,1);
//			num[1]=f[v][1];
			d[v]=0;
			if(flag) d[v]=1;
			for(int S=1;S<=sze[u]-sze[v];S++){
				int pp=0;
				for(int j=0;j<=S;j++) pp=(pp+h[cnt-1][j]*p[cnt+1][S-j]%mod)%mod;
//				if(v==9) cout<<S<<' '<<pp<<"fffff"<<'\n';
				for(int i=1;i<=dep[v];i++){
					d[v]=(d[v]+pp*f[v][i]%mod*i%mod*ksm(S+i,mod-2)%mod)%mod;
				}
			}
//			for(int i=1;i<=dep[v];i++) (d[v]+=ps*num[i]%mod*i%mod)%=mod;
			ans=(ans+(1-d[v])*sze[v]%mod)%mod;
//			cout<<v<<' '<<d[v]<<' '<<1*ksm(6,mod-2)%mod<<' '<<sze[v]<<'\n';
		}
		for(int i=0;i<=dep[u];i++) num[i]=0;
		calc(u,fa,1,1);
//		int ss=0;
		for(int i=1;i<=dep[u];i++) f[u][i]=num[i];
//		cout<<u<<' '<<ss<<'\n';
//		for(int i=1;i<=dep[u];i++) cout<<f[u][i]<<' ';
//		cout<<'\n';
//		if(u==17) for(auto v:g[u]) cout<<v<<"ffffff"<<'\n';
	}
}
//int calc(int n,int m){
//	return n*ksm(m,mod-2)%mod;
//}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) g[i].clear(),g[i].shrink_to_fit();
		for(int i=1;i<n;i++){
			int aa,bb;
			cin>>aa>>bb;
			g[aa].push_back(bb);
			g[bb].push_back(aa);
		}
		ans=0;
		if(C!=6&&C!=7) dfs(1,0);
//		cout<<(5*ksm(16,mod-2)%mod+6*ksm(18,mod-2))%mod<<'\n';
		if(C!=6&&C!=7) cout<<(ans+mod)%mod<<'\n';
		else cout<<0<<'\n';
	}
	return 0;
} 
/*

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

0 1
12
1 2
1 3
2 4
2 5
2 6
5 7
3 8
3 9 
9 10
1 11
11 12

0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4

665496238
549034400

117/20

*/
