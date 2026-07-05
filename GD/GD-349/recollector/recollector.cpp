#include<bits/stdc++.h>
using namespace std;
#define ll long long
// #define debug
const ll P=998244353;
const int N=5e3+10;
int test_id;
int n,fat[N];
vector<int>e[N]; 
ll len[N],eup[N],xup[N],dp[N][N];
ll qp(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=(a*a)%P)
		if(b&1) res=(res*a)%P;
	return res;
}
void dfs(int p,int fa){
	fat[p]=fa;
	for(auto v:e[p]) if(v^fa)
		dfs(v,p);
	ll sulen=0;
	for(auto v:e[p]) if(v^fa) (sulen+=len[v])%=P;
	for(auto v:e[p]) if(v^fa)
		(len[p]+=(len[v]+1)*(len[v]*qp(sulen,P-2)%P)%P)%=P,
		eup[v]=len[v]*qp(sulen,P-2)%P;
	if(!len[p]) len[p]=1;
	return;
}
void dfs2(int p,int fa){
	for(auto v:e[p]) if(v^fa){
		for(int j=0;j<=n;j++){
			if(j==0) (dp[v][j]+=dp[p][j]*eup[v]%P)%=P;
			else (dp[v][j]+=(dp[p][j-1]*xup[v]%P+dp[p][j]*eup[v]%P)%P)%=P;
		}
		dfs2(v,p);
	} 
	return;
}
namespace brute_{
	ll res;	
	ll ans[N],cnt[N],elen[N];
	bool ish[N];
	void solve(int p){ 
		len[p]=1;
		for(auto v:e[p]) if(v^fat[p]){
			cnt[v]=cnt[p]+(!ish[v]);
			solve(v);
		}
		ll sulen=0;
		for(auto v:e[p]) if(v^fat[p])
			(sulen+=len[v])%=P;
		for(auto v:e[p]) if((v^fat[p])&&ish[v])
			res=res*(len[v]*qp(sulen,P-2))%P, len[p]=len[v]+1;
		return;
	}
	void dfs(int p){
		if(p>n){
			res=1; 
			solve(1); 
			for(int i=1;i<=n;i++) (ans[i]+=cnt[i]*res%P)%=P;
			#ifdef debug
				for(int i=1;i<=n;i++) (eup[i]+=res*ish[i])%=P;
				for(int i=1;i<=n;i++) (elen[i]+=res*len[i]%P)%=P;
				cerr<<ish[2]<<" "<<res<<"\n";
			#endif
			return;
		}
		int sn=0; 
		for(auto v:e[p]) if(v^fat[p]){
			ish[v]=1; 
			dfs(p+1);
			ish[v]=0;
			++sn;
		}
		if(!sn) dfs(p+1);
		return;
	}
	void brute_solution(){
		for(int i=1;i<=n;i++) elen[i]=len[i]=cnt[i]=ans[i]=eup[i]=0;
		dfs(1);
		ll tot=0;
		for(int i=1;i<=n;i++) (tot+=ans[i])%=P;
		cout<<tot<<"\n";
		#ifdef debug
			for(int i=1;i<=n;i++) cerr<<eup[i]<<" ";
			cerr<<"\n";	
//			for(int i=1;i<=n;i++) cerr<<elen[i]<<" ";
//			cerr<<"\n";	
		#endif
		return;
	}		
}
void solve(){
	memset(dp,0,sizeof(dp));
	for(int i=1;i<=n;i++)
		e[i].clear(), len[i]=eup[i]=xup[i]=fat[i]=0;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	if(n<=20){
		brute_::brute_solution();
		return; 
	}
	#ifdef debug
		for(int i=1;i<=n;i++) cerr<<eup[i]<<" ";
		cerr<<"\n";	
//		for(int i=1;i<=n;i++) cerr<<len[i]<<" ";
//		cerr<<"\n";	
	#endif	
	for(int i=1;i<=n;i++) xup[i]=(1-eup[i]+P)%P;
	dp[1][0]=1;
	dfs2(1,0);
	ll tot=0;
	for(int i=1;i<=n;i++){
		ll res=0;
		for(int j=1;j<=n;j++)
			(res+=dp[i][j]*j%P)%=P;
		(tot+=res)%=P;
	}
	cout<<tot<<"\n";
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T; cin>>test_id>>T;
	while(T--) solve();
	return 0;
}
