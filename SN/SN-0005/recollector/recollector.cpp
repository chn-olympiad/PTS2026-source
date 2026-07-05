#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pr pair<int,int>
#define vi vector<int>
#define pb push_back
#define ptn putchar('\n');
#define For(i,l,r) for(int i=l;i<=r;i++)
#define Rof(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=5e3+10,mod=998244353;int TT,TID,tcase;
int n,f[5010][5010],f1[5010][5010],f2[5010][5010],sz[5010],ny[5010],ans,ff[5010],ll[5010],ss[5010],pp,dep[5010];
vi g[N];
int qmr(int x,int a){
	int res=1,p=x;
	while(a){
		if(a&1)res=res*p%mod;
		p=p*p%mod;
		a>>=1;
	}
	return res;
}
void print(int x){
	For(i,1,1000)For(j,1,1000)if(i*qmr(j,mod-2)%mod==x){
		cout<<i<<" "<<j<<endl;
		return;
	}
}
void dfs(int x,int fa){
	sz[x]=1;
	f1[0][0]=1;
	vi v;
	int ls=0;
	dep[x]=1;
	for(int y:g[x]){
		if(y==fa)continue;
		ll[y]=ls;
		dfs(y,x);
		dep[x]=max(dep[x],dep[y]+1);
		v.pb(y);
		For(i,0,ss[ls]){
			For(j,1,dep[y]){
				f1[y][i+j]=(f1[y][i+j]+f1[ls][i]*f[y][j])%mod;
			}
		}
		ss[y]=ss[ls]+dep[y];
		sz[x]+=sz[y];
		ls=y;
	}
	int cc=1;
	reverse(v.begin(),v.end());
	f2[0][0]=1;
	ls=0;
//	cout<<x<<endl;
	for(int y:v){
//		cout<<y<<" "<<ll[y]<<" "<<ls<<" "<<f1[5][1]<<" "<<f1[5][2]<<" "<<f1[5][3]<<endl;
		For(i,0,sz[x])ff[i]=0; 
		For(i,0,ss[ll[y]]){
			For(j,0,cc){
				ff[i+j]=(ff[i+j]+f1[ll[y]][i]*f2[ls][j])%mod;
			}
		}
		For(i,0,ss[ll[y]]+cc){
			For(j,1,dep[y]){
				f[x][j+1]=(f[x][j+1]+ff[i]*f[y][j]%mod*j%mod*ny[i+j])%mod;
				ans=(ans+ff[i]*f[y][j]%mod*j%mod*ny[i+j]%mod*sz[y])%mod;
			}
		}
//		cout<<x<<" "<<f[x][2]<<endl;print(f[x][2]);
		For(i,0,cc){
			For(j,1,dep[y]){
				f2[y][i+j]=(f2[y][i+j]+f2[ls][i]*f[y][j])%mod;
			}
		}
		ls=y;
		cc+=dep[y];
	}
//	for(int y:g[x]){
//		if(y==fa)continue;
//		For(i,1,sz[x])f2[i]=f1[i];
//		int nw=qmr(f[y][1],mod-2);
//		For(i,1,sz[x]-sz[y]){
//			f2[i]=f2[i]*nw%mod;
//			For(j,1,sz[y]){
//				f2[i+j]=(f2[i+j]-f2[i]*f[y][j]%mod+mod)%mod;
//			}
//		}
//		For(i,1,sz[x]-sz[y]){
//			For(j,1,sz[y]){
//				f[x][j+1]=(f[x][j+1]+f2[i]*f[y][j]%mod*j%mod*ny[i+j])%mod;
//				ans=(ans+f2[i]*f[y][j]%mod*j%mod*ny[i+j]%mod*sz[y])%mod;
//			}
//		}
//	}
	if(fa)pp+=sz[x];
	if(g[x].size()==1)f[x][1]=1;
//	cout<<x<<endl;
//	For(i,1,n)cout<<f[x][i]<<" ";ptn;
}
void Solve(){
	cin>>n;
	For(i,1,n-1){
		int x,y;
		scanf("%lld%lld",&x,&y);
		g[x].pb(y);
		g[y].pb(x);
	}
	dfs(1,0);
//	cout<<pp<<endl;
	cout<<(pp-ans+mod)%mod<<endl;
	ans=pp=0;
	For(i,1,n){
		g[i].clear();
		dep[i]=ss[i]=ll[i]=0;
		For(j,1,n)f[i][j]=f1[i][j]=f2[i][j]=0;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	For(i,1,N-1)ny[i]=qmr(i,mod-2);
	cin>>TID>>TT;
	for(tcase=1;tcase<=TT;tcase++)Solve();
	return 0;
}
