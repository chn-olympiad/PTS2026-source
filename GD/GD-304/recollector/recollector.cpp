#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5003,P=998244353;
int c,t,n,x,y,sz[N],dep[N],sl[N],sr[N];
ll f[N][N],ans,inv[N],l[N][N],r[N][N],h[N];
vector<int>g[N];
ll qpow(ll a,int b){
	ll s=1;
	while(b){
		if(b%2)s=s*a%P;
		a=a*a%P,b/=2;
	}
	return s;
}
void dfs(int x,int fa){
	sz[x]=dep[x]=1;
	for(int y:g[x]){
		if(y==fa)continue;
		dfs(y,x);
		sz[x]+=sz[y],dep[x]=max(dep[x],dep[y]+1);
	}
	for(int i=1;i<=dep[x];i++)f[x][i]=0;
	if(dep[x]==1){
		f[x][1]=1;
		return;
	}
	sl[0]=0,l[0][0]=1;
	for(int i=1;i<=n;i++)l[0][i]=0;
	for(int i=1;i<=g[x].size();i++){
		int y=g[x][i-1];
		sl[i]=sl[i-1];
		for(int j=0;j<=sl[i];j++)l[i][j]=l[i-1][j];
		if(y==fa)continue;
		sl[i]+=dep[y];
		for(int j=sl[i-1]+1;j<=sl[i];j++)l[i][j]=0;
		for(int j=sl[i];~j;j--){
			l[i][j]=0;
			for(int k=max(1,j-sl[i-1]);k<=dep[y]&&k<=j;k++)(l[i][j]+=l[i][j-k]*f[y][k])%=P;
		}
	}
	sr[g[x].size()+1]=0,r[g[x].size()+1][0]=1;
	for(int i=1;i<=n;i++)r[g[x].size()+1][i]=0;
	for(int i=g[x].size();i;i--){
		int y=g[x][i-1];
		sr[i]=sr[i+1];
		for(int j=0;j<=sr[i];j++)r[i][j]=r[i+1][j];
		if(y==fa)continue;
		sr[i]+=dep[y];
		for(int j=sr[i+1]+1;j<=sr[i];j++)r[i][j]=0;
		for(int j=sr[i];~j;j--){
			r[i][j]=0;
			for(int k=max(1,j-sr[i+1]);k<=dep[y]&&k<=j;k++)(r[i][j]+=r[i][j-k]*f[y][k])%=P;
		}
	}
	for(int i=1;i<=g[x].size();i++){
		int y=g[x][i-1];
		if(y==fa)continue;
		int s=sl[i-1]+sr[i+1];
		for(int j=0;j<=s;j++)h[j]=0;
		for(int a=0;a<=sl[i-1];a++)for(int b=0;b<=sr[i+1];b++)(h[a+b]+=l[i-1][a]*r[i+1][b])%=P;
		for(int j=1;j<=dep[y];j++){
			for(int k=0;k<=s;k++){
				ll p=f[y][j]*h[k]%P*j%P*inv[j+k]%P;
				(f[x][j+1]+=p)%=P,(ans+=(sz[x]-sz[y]-1)*p)%=P;
			}
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			g[i].clear();
			inv[i]=qpow(i,P-2);
		}
		ans=0;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
}