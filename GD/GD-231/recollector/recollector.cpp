#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define fd(i,r,l) for(int i=r;i>=l;i--)
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
using namespace std;
bool be;
template<typename T>inline void cmax(T&x,T y){x=(x>y?x:y);}
template<typename T>inline void cmin(T&x,T y){x=(x<y?x:y);}
inline void read(int&x){
	x=0;
	int b=1;
	char c=getchar();
	while(c<48||c>57)b=(c=='-'?-b:b),c=getchar();
	while(c>=48&&c<=57)x=x*10+(c^48),c=getchar();
	x*=b;
}
void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar((x%10)^48);
}
const int mod=998244353;
inline int qp(int x,int y){
	int ans=1;
	while(y){
		if(y&1)ans=1ll*ans*x%mod;
		x=1ll*x*x%mod,y>>=1;
	}
	return ans;
}
int inv[5005];
void init(){
	fo(i,1,5000)inv[i]=qp(i,mod-2);
}
int n,x,y,fa[5005],a[5005][5005],a_[5005][5005],dp[5005][5005],p[5005],dep[5005],tmp[5005],ans,arknights[5005];
vector<int>v[5005];
//int tot1,tot2,tot3;
void dfs(int x,int f){
	fa[x]=f;
	if(f&&v[x].size()==1)return dp[x][1]=dep[x]=arknights[x]=1,void();
	int siz=0;
	a[x][0]=1;
	for(int i:v[x])if(i^f){
		dfs(i,x),siz+=dep[i],cmax(dep[x],dep[i]);
		fo(j,0,siz)tmp[j]=0;
		fo(j,0,siz-dep[i])fo(k,1,dep[i])tmp[j+k]=(tmp[j+k]+1ll*a[x][j]*dp[i][k]%mod)%mod;
		fo(j,0,siz)a[x][j]=tmp[j];
	}
//	cout<<siz<<'\n';
	for(int i:v[x])if(i^f){
		int jb=qp(dp[i][arknights[i]],mod-2);
		fo(j,arknights[i],arknights[i]+siz-dep[i]){
			int t=a[x][j];
			fo(k,arknights[x]+1,min(dep[i],j))t=(t-1ll*dp[i][k]*a_[i][j-k]%mod+mod)%mod;
//			cout<<";;;;;;;;;;;;;; "<<i<<' '<<j<<' '<<t<<' '<<a[x][j]<<'\n';
			a_[i][j-arknights[i]]=1ll*t*jb%mod;
		}
//		cout<<"++++++++++++++++_+_+++_++_+>:+_+L+<+_M<++_   "<<i<<' '<<jb<<'\n';
//		fo(j,0,siz)cout<<a_[i][j]<<" \n"[j==siz];
//		fo(k,1,siz){
//			int t=qp(k,mod-2);
//			fo(j,1,min(k,dep[i])){
//				int tp=1ll*j*t%mod*dp[i][j]%mod*a_[i][k-j]%mod;
//				dp[x][j+1]=(dp[x][j+1]+tp)%mod,p[i]=(p[i]+tp)%mod;
//				tot3++;
////				cout<<"ZHUANYI "<<i<<' '<<k<<' '<<x<<' '<<j+1<<' '<<tp<<'\n';
//			}
//		}
		fo(j,1,dep[i])fo(k,0,siz-dep[i]){
			int tp=1ll*j*inv[k+j]%mod*dp[i][j]%mod*a_[i][k]%mod;
			dp[x][j+1]=(dp[x][j+1]+tp)%mod,p[i]=(p[i]+tp)%mod;
//			tot3++;
		}
	}
	dep[x]++;
//	cout<<"-- "<<x<<' '<<dep[x]<<' '<<siz<<'\n';
//	fo(i,1,dep[x])cout<<dp[x][i]<<" \n"[i==dep[x]];
//	fo(i,1,siz)cout<<a[x][i]<<" \n"[i==siz];
//	for(int i:v[x])if(i^f)cout<<p[i]<<' ';
//	cout<<'\n';
	while(!dp[x][arknights[x]])arknights[x]++;
}
void dfs2(int x,int f,int E){
	ans=(ans+E)%mod;
	for(int i:v[x])if(i^f)dfs2(i,x,(E+1-p[i]+mod)%mod);
}
void solve(int _){
	cin>>n;
	if(n==1)return cout<<"0\n",void();
	fo(i,0,n){
		v[i].clear(),p[i]=dep[i]=arknights[i]=0;
		fo(j,0,n)a_[i][j]=a[i][j]=dp[i][j]=0;
	}
	fo(i,2,n)cin>>x>>y,v[x].pb(y),v[y].pb(x);
	dfs(1,0),ans=0,dfs2(1,0,0);
	cout<<ans<<'\n';
//	cerr<<tot1<<' '<<tot2<<' '<<tot3<<endl;
}
bool bg;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	init();
	int C,T=1;
	cin>>C>>T;
	fo(_,1,T)solve(_);
	cerr<<endl<<abs((&bg)-(&be))/1048576.;
	return 0;
}
/*
665496238
549034400

609523566

1 1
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

1 1
14
1 2
2 3
2 4
4 5
1 6
6 7
7 8
6 9
9 10
6 11
11 12
6 13
6 14

*/
