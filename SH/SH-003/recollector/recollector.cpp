#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
const int N=5005;
int n,sz[N];
ll ans,f[N][N],g[N],t[N],iv[N],tx;
vector<int> to[N];
#define ck(x) ((tx=x)>=mod?tx-mod:tx)

ll qp(ll a){
	ll b=mod-2,c=1;
	while(b){
		if(b&1)c=c*a%mod;a=a*a%mod;b>>=1;
	}return c;
}

void init(){
	for(int i=0;i<=n;i++){
		for(int j=0;j<=n;j++)f[i][j]=0;
		g[i]=t[i]=sz[i]=0;
		vector<int>().swap(to[i]);
	}ans=0;
}

void dfs(int x,int fa){
	vector<int> tl;
	for(auto i:to[x])
		if(i!=fa)dfs(i,x);
	int s=0,ex=0,nw;g[0]=1;
	for(auto i:to[x]){
		if(i==fa)continue;
		nw=0;while(f[i][nw]==0)nw++;ex+=nw;
		for(int j=0;j<=s+sz[i]-nw;j++)t[j]=0;
		for(int j=0;j<=s;j++)
			for(int k=0;k<=sz[i]-nw;k++)
				t[j+k]=(t[j+k]+g[j]*f[i][k+nw])%mod;
		s+=sz[i]-nw;
		for(int j=0;j<=s;j++)g[j]=t[j];
	}sz[x]=s+ex+1;
	if(sz[x]==1){f[x][1]=1;return;}
	// cerr<<"calc: "<<x<<" "<<s<<" "<<ex<<"\n";
	// for(int j=0;j<=s;j++)cerr<<g[j]<<" ";cerr<<"\n";
	for(auto i:to[x]){
		if(i==fa)continue;
		nw=0;while(f[i][nw]==0)nw++;
		ll inv=qp(f[i][nw]);
		for(int j=0;j<=s-sz[i]+nw;j++){t[j]=g[j];
			for(int k=1;k<=min(j,sz[i]-nw);k++)
				t[j]=ck(t[j]-t[j-k]*f[i][k+nw]%mod+mod);
			t[j]=t[j]*inv%mod;
		}
		// cerr<<"do: "<<i<<"\n";
		// for(int j=0;j<=s-sz[i]+nw;j++)cerr<<t[j]<<" ";cerr<<"\n";
		for(int j=0;j<=s-sz[i]+nw;j++)
			for(int k=nw;k<=sz[i];k++){
				f[x][k+1]=(f[x][k+1]+t[j]*f[i][k]%mod*k%mod*iv[j+ex-nw+k])%mod;
				ans=(ans+t[j]*f[i][k]%mod*(j+ex-nw)%mod*iv[j+ex-nw+k]%mod*sz[i])%mod;
			}
	}
	// cerr<<"now: "<<x<<" "<<sz[x]<<"\n";
	// for(int i=0;i<=sz[x];i++)cerr<<f[x][i]<<" ";cerr<<"\n";
}

void solve(){
	init();cin>>n;int x,y;
	for(int i=1;i<n;i++)cin>>x>>y,
		to[x].push_back(y),to[y].push_back(x);
	dfs(1,0);cout<<ans<<"\n";
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	iv[1]=1;for(int i=2;i<N;i++)
		iv[i]=(mod-mod/i)*iv[mod%i]%mod;
	int o,T;cin>>o>>T;while(T--)solve();
}