//SN-1007
//cfl422 xianshitieyizhongxue tf 931
#include <bits/stdc++.h>
using namespace std;
#define endl "\n"
#define fir first
#define sec second
#define pb push_back
#define mkp make_pair
#define sz(s) (ll)(s.size())
#define all(v) v.begin(),v.end()
#define strep(i,s) for(int i=0;i<sz(s);i++)
#define streps(i,s) for(auto i:s)
#define fastread ios::sync_with_stdio(false);cin.tie(0);cout.tie(0)
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
typedef pair<ll,ll> pl;
void solve();


#define Mode 1 //0是控制台交互，1是提交，2是测大样例
//交卷时一定要改成1

#define filename  "recollector" //文件名 

string testcase;
signed main() {
#if Mode == 1
	freopen(filename".in","r",stdin);
	freopen(filename".out","w",stdout);
#elif Mode == 2
	cin>>testcase;
	freopen((filename+testcase+".in").c_str(),"r",stdin);
	freopen((filename+testcase+".out").c_str(),"w",stdout);
#endif
	solve();
	return 0;
}
#define is_digit(c) ((c)>='0'&&(c)<='9')
inline ll rd() {
//	ll ret=0;
//	int flag=1;
//	char c=getchar();
//	while(!is_digit(c)&&c!='-') c=getchar();
//	if(c=='-') {
//		flag=-1;
//		c=getchar();
//	}
//	return ret;
	ll r;
	cin>>r;
	return r;
}
const int maxn=5002,mod=998244353;
ll inv[maxn];
ll power(ll x,ll y) {
	ll ret=1;
	while(y) {
		if(y&1) ret=ret*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return ret;
}
void init() {
	for(int i=1; i<=5000; i++)
		inv[i]=power(i,mod-2);
}
int cid,aqx,n;
vector<int> e[maxn];
int f[maxn],siz[maxn];
int dp[maxn][maxn],dp2[maxn][maxn],dp3[maxn];
//dp[i][j]:第i个点儿子重链长度总和为j的概率，dp2[i][j]:第i个点向上传长度为j的重链的概率，dp3[i]:第i个点其向父亲得边为重边的概率
ll invdp2[maxn][maxn];
int tp[maxn],tp2[maxn];
#define add(x,y) x=((x)+(y))%mod
#define del(x,y) x=((x)-(y)+mod)%mod;
void dfs(int pos,int fa) {
	f[pos]=fa;
	siz[pos]=1;
	if(sz(e[pos])-(fa!=0)==0) {
		dp[pos][1]=1;
		dp2[pos][1]=1;
		invdp2[pos][1]=1;
		return ;
	}
	bool used=false;
	streps(son,e[pos]) 
	if(son!=fa){
		dfs(son,pos);
		if(!used){
			for(int i=1;i<=siz[son];i++){
				dp[pos][i]=dp2[son][i];
			}
			siz[pos]+=siz[son];
			used=true;
		}
		else{
			for(int i=1; i<=siz[pos]+siz[son]; i++) tp[i]=0;
			for(int i=1; i<=siz[pos]; i++)
				if(dp[pos][i])
				for(int j=1; j<=siz[son]; j++)
					add(tp[i+j],1ll*dp[pos][i]*dp2[son][j]%mod);
			siz[pos]+=siz[son];
			for(int i=1; i<=siz[pos]; i++){
				dp[pos][i]=tp[i];
			}
//			cout<<endl;
		}
	}
	streps(son,e[pos]) 
	if(son!=fa){
		//将son的贡献撤回掉
		for(int i=1; i<=siz[pos]; i++) tp[i]=dp[pos][i];
		for(int i=1; i<=siz[pos]-siz[son]; i++) tp2[i]=0;
		for(int i=1; i<=siz[pos]-siz[son]; i++) {
			tp2[i]=tp[i+1]*invdp2[son][1]%mod;
			for(int j=2; j<=siz[son]; j++)
				del(tp[i+j],tp2[i]*invdp2[son][j]%mod);
		}
//		cout<<pos<<" "<<son<<" : ";
//		for(int i=1;i<=siz[pos]-siz[son];i++) cout<<tp2[i]<<" ";
//		cout<<endl;
		for(int i=1; i<=siz[son]; i++) 
		if(dp2[son][i]){
			for(int j=1; j<=siz[pos]-siz[son]; j++) {
				add(dp3[son],dp2[son][i]*tp2[j]%mod*j%mod*inv[i+j]%mod);
				add(dp2[pos][j+1],dp2[son][i]*tp2[j]%mod*j%mod*inv[i+j]%mod);
//				cout<<pos<<" "<<son<<" "<<i<<" "<<j<<" : "<<dp2[son][i]<<" "<<tp2[j]<<endl;
			}
		}
	}
	for(int i=1;i<=siz[pos];i++) if(dp2[pos][i]) invdp2[pos][i]=power(dp2[pos][i],mod-2);
}
ll lian[maxn];
void dfs2(int pos,int fa){
	streps(son,e[pos])
	if(son!=fa){
		lian[son]=(lian[pos]+(mod+1ll-dp3[son]))%mod; 
		dfs2(son,pos);
	}
}
void solve() {
#if Mode != 0
	fastread;
#endif
	init();
	cid=rd();
	aqx=rd();
	while(aqx--) {
		n=rd();
		for(int i=1; i<=n; i++) {
			e[i].clear();
			siz[i]=f[i]=lian[i]=0;
			for(int j=0; j<=n; j++){
				dp[i][j]=0;
				dp2[i][j]=0;
				invdp2[i][j]=0;
			}
			dp3[i]=0;
		}
		for(int i=1; i<n; i++) {
			int u=rd(),v=rd();
			e[u].pb(v);
			e[v].pb(u);
		}
		dfs(1,0);
		dfs2(1,0);
		ll ans=0;
		for(int i=1;i<=n;i++) add(ans,lian[i]);
		cout<<ans<<endl;
//		for(int i=1;i<=n;i++){
//			cout<<i<<" :  "<<dp3[i]<<" "<<lian[i]<<endl;
//			for(int j=1;j<=n;j++)
//				cout<<i<<" "<<j<<" : "<<dp[i][j]<<" "<<dp2[i][j]<<endl;
//			}
	}
}
