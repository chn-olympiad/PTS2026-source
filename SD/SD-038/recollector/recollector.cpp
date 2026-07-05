#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ve vector
#define pb push_back
#define p_q priority_queue
#define fi first
#define se second
#define lowbit ((x)&(-(x)))
#define endl '\n'
using namespace std;
namespace cute_fzj_kuai_ruarua{
	const ll mod=998244353;
	ll ksm(ll a,ll b){
		ll fac=1;
		while(b){
			if(b&1) fac=fac*a%mod;
			a=a*a%mod;
			b>>=1;
		}
		return fac;
	}
	int cid;
	int n;
	ve<int>tr[5001],a[5001],now;
	int inv[5001],dp[5001][5001],f[5001][5001],g[5001][5001],g1[5001][5001],cnt[5001][5001],tmp[5001],tmp1[5001],tmp2[5001];
	int g_[5001][5001],g1_[5001][5001],cnt_[5001][5001];
	int siz[5001],vis[5001][5001],s1[5001],s2[5001];
	void dfs(int x,int fa){
		siz[x]=1;
		int son=0;
		for(int i=0;i<=n;i++){
			vis[x][i]=0;
		}
		for(auto y:tr[x]){
			if(y==fa) continue;
			son++;
			dfs(y,x);
			for(auto i:a[y]){
				vis[x][i+1]=1;
			}
			siz[x]+=siz[y];
		}
		now.clear();
		now.pb(0);
		for(auto y:tr[x]) if(y!=fa) now.pb(y);
		if(!son){
			vis[x][1]=1;
			dp[x][1]=1;
			a[x].pb(1);
			return ;
		}
		for(int i=0;i<=siz[x];i++){
			if(vis[x][i]) a[x].pb(i);
		}
		for(int i=0;i<=n;i++){
			g_[son+1][i]=0;
			g1_[son+1][i]=0;
			cnt_[son+1][i]=0;
		}
		cnt[0][0]=1;
		g1[0][0]=1;
		s1[0]=1;
		s2[son+1]=1;
		int _=1;
		for(int i=1;i<=son;i++){
			for(int j=0;j<=_;j++){
				for(int k:a[now[i]]){
					tmp[j+k]=(tmp[j+k]+g[i-1][j]+1ll*f[now[i]][k]*cnt[i-1][j]%mod)%mod;
					tmp1[j+k]=(tmp1[j+k]+1ll*g1[i-1][j]*dp[now[i]][k]%mod)%mod;
					tmp2[j+k]=(tmp2[j+k]+cnt[i-1][j])%mod;
				}
			}
			_+=siz[now[i]];
			s1[i]=s1[i-1]+siz[now[i]];
			for(int j=0;j<=_;j++){
				g[i][j]=tmp[j];
				tmp[j]=0;
				g1[i][j]=tmp1[j];
				tmp1[j]=0;
				cnt[i][j]=tmp2[j];
				tmp2[j]=0;
			}
		}
		cnt_[son+1][0]=1;
		g1_[son+1][0]=1;
		_=1;
		for(int i=son;i;i--){
			for(int j=0;j<=_;j++){
				for(int k:a[now[i]]){
					tmp[j+k]=(tmp[j+k]+g_[i+1][j]+1ll*f[now[i]][k]*cnt_[i+1][j]%mod)%mod;
					tmp1[j+k]=(tmp1[j+k]+1ll*g1_[i+1][j]*dp[now[i]][k]%mod)%mod;
					tmp2[j+k]=(tmp2[j+k]+cnt_[i+1][j])%mod;
				}
			}
			_+=siz[now[i]];
			s2[i]=s2[i+1]+siz[now[i]];
			for(int j=0;j<=_;j++){
				g_[i][j]=tmp[j];
				tmp[j]=0;
				g1_[i][j]=tmp1[j];
				tmp1[j]=0;
				cnt_[i][j]=tmp2[j];
				tmp2[j]=0;
			}
		}
		for(int i=1;i<=son;i++){
			for(int j=0;j<=s1[i-1];j++){
				for(int k=0;k<=s2[i+1];k++){
					tmp[j+k]=(tmp[j+k]+1ll*g[i-1][j]*cnt_[i+1][k]%mod+1ll*g_[i+1][k]*cnt[i-1][j]%mod)%mod;
					tmp1[j+k]=(tmp1[j+k]+1ll*g1[i-1][j]*g1_[i+1][k]%mod)%mod;
					tmp2[j+k]=(tmp2[j+k]+1ll*cnt[i-1][j]*cnt_[i+1][k]%mod)%mod;
				}
			}
			int _=s1[i-1]+s2[i+1];
			for(auto j:a[now[i]]){
				ll sum1=0,sum2=0;
				for(int k=0;k<=_;k++){
					sum1=(sum1+1ll*inv[j+k]*(tmp[k]+1ll*tmp2[k]*f[now[i]][j]%mod)%mod)%mod;
					sum2=(sum2+1ll*inv[j+k]*(1ll*tmp1[k]*dp[now[i]][j]%mod)%mod)%mod;
				}
				f[x][j+1]=(f[x][j+1]+1ll*j*(sum1+1ll*sum2*(siz[x]-siz[now[i]]-1)%mod)%mod)%mod;
				dp[x][j+1]=(dp[x][j+1]+1ll*j*sum2%mod)%mod;
			}
			for(int j=0;j<=_;j++){
				tmp[j]=0;
				tmp1[j]=0;
				tmp2[j]=0;
			}
		}
	}
	void solve(){
		cin>>n;
		for(int i=1;i<=n;i++) tr[i].clear();
		for(int i=1;i<=n;i++) a[i].clear();
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			tr[x].pb(y);
			tr[y].pb(x);
		}
		for(int i=1;i<=n;i++){
			for(int j=0;j<=n;j++){
				f[i][j]=0;
				dp[i][j]=0;
			}
		}
		dfs(1,0);
		ll ans=0;
		for(int i=0;i<=n;i++) ans=(ans+f[1][i])%mod;
		cout<<ans<<endl;
	}
	void main(){
		for(int i=1;i<=5000;i++){
			inv[i]=ksm(i,mod-2);
		}
		int T;
		cin>>cid>>T;
		while(T--) solve();
	}
}
using namespace cute_fzj_kuai_ruarua;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cute_fzj_kuai_ruarua::main();
	return 0;
}
