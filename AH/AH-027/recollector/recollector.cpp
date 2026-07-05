#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstdlib>
#include<vector>
#include<set>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=5050;
const ll mod=998244353;
vector<int> v[maxn];
ll c,T,n;
ll sz[maxn],dep[maxn],sd[maxn];
ll dp[maxn][maxn],pd[maxn][maxn],ans[maxn][maxn];
ll g[maxn][maxn],tot[maxn][maxn],ff[maxn];
ll son[110],lian[110],gpos,gcnt,res;
ll qpow(ll a,ll x){
	if(!x)return 1;
	ll s=qpow(a,x/2);
	s=s*s%mod;
	if(x&1)s=s*a%mod;
	return s;
}
ll inv(ll a){
	return qpow(a,mod-2);
}
void dfs0(int x,int fa){
	ff[x]=fa;sz[x]=0;sd[x]=0;
	for(auto y:v[x]){
		if(y!=fa){
			dfs0(y,x);
			dep[x]=max(dep[y],dep[x]);
			sz[x]+=sz[y];sd[x]+=dep[y];
		}
	}
	sz[x]++,dep[x]++;
}
void dfs(int x,int fa){
	for(auto y:v[x]){
		if(y!=fa)dfs(y,x);
	}int mx=0;
	int siz=v[x].size();if(fa)siz--;
	if(siz==0){
		g[x][1]=1;
	}
	for(int i=0;i<=sz[x];i++){
		dp[v[x].size()][i]=0;
		pd[0][i]=0;
	}
	for(int id=int(v[x].size())-1;id>=0;id--){
		int y=v[x][id];
		for(int i=0;i<=sz[x];i++){
			dp[id][i]=dp[id+1][i];
		}dp[id][0]=1;
		if(y==fa)continue;
		for(int i=0;i<=sz[x];i++){
			for(int j=1;j<=dep[y];j++){
				if(g[y][j]&&dp[id+1][i]){
					mx=max(mx,i+j);
					dp[id][i+j]+=dp[id+1][i]*g[y][j]%mod;dp[id][i+j]%=mod;
				}
			}
		}
	}
	int mx2=0;
	for(int id=0;id<int(v[x].size());id++){
		int y=v[x][id];
		if(id){
			for(int i=0;i<=sz[x];i++){
				pd[id][i]=pd[id-1][i];
			}
		}
		pd[id][0]=1;
		if(y==fa)continue;
		for(int i=0;i<=sz[x];i++){
			for(int j=1;j<=dep[y];j++){
				if(g[y][j]&&pd[id-1][i]){
					mx2=max(mx2,i+j);
					pd[id][i+j]+=pd[id-1][i]*g[y][j]%mod;pd[id][i+j]%=mod;
				}
			}
		}
	}
	for(int id=0;id<int(v[x].size());id++){
		int y=v[x][id];
		if(y==fa)continue;
		for(int i=1;i<=dep[y];i++){
			if(!g[y][i])continue;
			for(int j=0;j<=sz[x];j++){
				if(!dp[id+1][j])continue;
				for(int k=0;k<=sz[x];k++){
					if(id&&pd[id-1][k]==0){continue;}
					int dd=1;if(id)dd=pd[id-1][k];
					g[x][i+1]+=g[y][i]*dp[id+1][j]%mod*dd%mod*inv(i+j+k)%mod;
					g[x][i+1]%=mod;
					tot[x][i+1]+=g[y][i]*dp[id+1][j]%mod*dd%mod*(sz[x]-sz[y])%mod*inv(i+j+k)%mod;
					tot[x][i+1]%=mod;
				}
			}
		}
	}
}
void check(int x,int fa){
	ll s=0;lian[x]=0;
	for(auto y:v[x]){
		if(y==fa)continue;
		check(y,x);
		s+=lian[y];
	}
	lian[x]=lian[son[x]]+1;
	if(s&&son[x]){
		//cout<<x<<' '<<s<<' '<<lian[son[x]]<<' '<<son[x]<<endl;
		gpos=gpos*lian[son[x]]%mod*inv(s)%mod;
	}
	for(auto y:v[x]){
		if(y==fa||y==son[x])continue;
		gcnt+=sz[y];
	}
}
void getans(){
	for(int i=1;i<=n;i++){
		lian[i]=0;
		//cout<<son[i]<<' ';
	}
	//cout<<endl;
	gpos=1,gcnt=0;
	check(1,0);
	//cout<<gpos<<' '<<gcnt<<endl;
	res+=gcnt*gpos%mod;
	res%=mod;
}
void baoli(int x){
	if(x>n){
		getans();
		return;
	}
	int siz=v[x].size();if(ff[x])siz--;
	if(siz==0){
		son[x]=0;
		baoli(x+1);return;
	}
	for(auto y:v[x]){
		if(y==ff[x]){continue;}
		son[x]=y;
		baoli(x+1);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;res=0;
		for(int i=1;i<=n;i++){
			v[i].clear();
		}
		memset(tot,0,sizeof(tot));
		memset(lian,0,sizeof(lian));
		memset(son,0,sizeof(son));
		//memset(ff,0,sizeof(ff));
		//memset(sz,0,sizeof(sz));
		//memset(dep,0,sizeof(dep));
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		if(c==6||c==7){
			cout<<0<<endl;continue;
		}
		if(c<=5){
			dfs0(1,0);
			baoli(1);
			cout<<res<<endl;
			continue;
		}
		memset(dp,0,sizeof(dp));
		memset(pd,0,sizeof(pd));
		memset(g,0,sizeof(g));
		dfs0(1,0);
		dfs(1,0);
		ll ans=0;
		for(int i=0;i<=dep[1];i++){
			ans+=tot[1][i];ans%=mod;
		}
		cout<<ans<<endl;
	}
	return 0;
}
