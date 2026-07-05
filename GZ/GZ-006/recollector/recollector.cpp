#include <bits/stdc++.h>
#define int long long
#define PII pair<int,int>
#define upp(a,x,y) for(int a=x;a<=y;a++)
#define dww(a,x,y) for(int a=x;a>=y;a--)
#define pb push_back
#define endl '\n'
using namespace std;
const int N=5010,X=998244353;
vector<int> e[N];
int n,cid;
int cnt=0;
int f[N][N],dep[N],g[N][2][N],gg[2][N],ff[N];
int inv[N];
int qmi(int x,int y=X-2) {
	int res=1;
	while(y) {
		if(y&1) res=res*x%X;
		x=x*x%X;
		y>>=1;
	}
	return res;
}
void dfs(int u,int fa) {
	dep[u]=1;
	ff[u]=fa;
	int sumd=0;
	for(auto j:e[u]) {
		if(j==fa) continue;
		dfs(j,u);
		dep[u]=max(dep[u],dep[j]+1);
		sumd+=dep[j];
	}
	upp(i,0,(int)e[u].size()-1) {
		int j=e[u][i];
		if(j==fa) continue;
		
		int all=0,la=0;
		upp(j,0,sumd) g[u][0][j]=g[u][1][j]=0; 
		g[u][0][0]=1;
		int flag=0;
		for(auto k:e[u]) {
			if(k==fa||k==j) continue;
			flag^=1;
			upp(o,0,la) g[u][flag][o]=0;
			dww(o,all,0) {
				upp(dd,0,dep[k]) {
					g[u][flag][o+dd]=(g[u][flag][o+dd]+g[u][!flag][o]*f[k][dd])%X;
				}
			}
			la=all;
			all+=dep[k];
		}
		
		upp(k,1,dep[j]) {
			upp(l,0,all) {
				f[u][k+1]=(f[u][k+1]+f[j][k]*g[u][flag][l]%X*inv[l+k]%X*k)%X;
			}
		}
	}
	if(n==1||(u!=1&&e[u].size()==1)) {
		f[u][1]=1;
	} 
}
void solve() {
	memset(f,0,sizeof f);
	memset(gg,0,sizeof gg);
	memset(g,0,sizeof g);
	upp(i,1,n) e[i].clear();
	cin>>n;
	upp(i,1,n) inv[i]=qmi(i);
	inv[0]=1;
	upp(i,1,n-1) {
		int x,y;cin>>x>>y;
		e[x].pb(y),e[y].pb(x);
	}
	dfs(1,-1);
	int ans=0;
	upp(i,1,n) {
		int tmp=i;
		int sum=0;
		while(ff[tmp]!=-1) {
			int all=0,la=0;
			bool flag=0;
			memset(gg,0,sizeof gg);
			gg[flag][0]=1;
			for(auto j:e[ff[tmp]]) {
				if(j==ff[ff[tmp]]||j==tmp) continue;
				flag^=1;
				upp(k,0,la) gg[flag][k]=0;
				dww(k,all,0) {
					upp(l,0,dep[j]) {
						gg[flag][k+l]=(gg[flag][k+l]+gg[!flag][k]*f[j][l])%X;
					}
				}
				la=all;
				all+=dep[j];
			}
			upp(j,1,dep[tmp]) {
				upp(l,0,all) {
					sum=(sum+(f[tmp][j]*gg[flag][l]%X*inv[l+j]%X*l%X))%X;
				}
			} 
			tmp=ff[tmp];
		}
		ans=(ans+sum)%X;
	}
	cout<<(ans+X)%X<<endl;
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(),cout.tie();
	int tt;cin>>cid>>tt;
	while(tt--) solve();
//	cerr<<"**"<<cnt<<endl;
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

*/
