#include<bits/stdc++.h>
using namespace std;
using ui=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
using u128=__uint128_t;
using pii=pair<int,int>;
#define fi first
#define se second
constexpr int N=55,M=2005,mod=998244353,INF=1e9;
inline ll add(ll x,ll y){return (x+=y)>=mod&&(x-=mod),x;}
inline ll Add(ll &x,ll y){return x=add(x,y);}
inline ll sub(ll x,ll y){return (x-=y)<0&&(x+=mod),x;}
inline ll Sub(ll &x,ll y){return x=sub(x,y);}
inline ll qpow(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1)res=res*a%mod;
	return res;
}
int n,K,h[N];char s[N],t[N];
namespace sub0{
inline int calc(int x){
	if(x<n)return (x*(x+1)>>1);
	else return ((x<<1)-n+2)*(n-1)>>1;
}
inline void work(){
	if(K<calc(n)){
		cout<<"Impossible\n";
		return;
	}
	static int f[M],op[M];
	for(int i=0;i<=K;i++)
		f[i]=INF,op[i]=0;
	for(int i=n;i<=K;i++)
		if(calc(i)<=K)
			f[calc(i)]=i,op[calc(i)]=i;
		else
			break;
	for(int i=1;i<=K;i++){
		int val=calc(i);
		for(int j=0;j+val<=K;j++){
			int tmp=f[j]+i+1;
			if(tmp<f[j+val])
				f[j+val]=tmp,op[j+val]=i;
		}
	}
	vector<int> vec;
	int cur=K;
	while(cur){
		int k=op[cur];
		vec.emplace_back(k),cur-=calc(k);
	}
	sort(vec.begin(),vec.end(),greater<int>());
	for(int i=0;i<(int)vec.size();i++){
		if(i)cout<<'1';
		for(int j=0;j<vec[i];j++)
			cout<<'0';
	}
	cout<<'\n';
}
}
namespace sub1{
struct node{
	int i,j,k;bool op,c;
	node(){i=j=k=op=c=0;}
	node(int _i,int _j,int _k,bool _op,bool _c){i=_i,j=_j,k=_k,op=_op,c=_c;}
};
bool dp[155][N][M][2];node opt[155][N][M][2];
inline void upd(int i,int j,int k,bool op,const node &v){
	if(i<=150&&j<=i&&j<=n&&k<=K&&!dp[i][j][k][op])
		dp[i][j][k][op]=1,opt[i][j][k][op]=v;
}
inline void find(int i,int j,int k,bool op){
	if(!i){
		cout<<'\n';
		return;
	}
	else{
		node o=opt[i][j][k][op];
		cout<<o.c;
		find(o.i,o.j,o.k,o.op);
	}
}
inline void work(){
	for(int i=0;i<=150;i++)
		for(int j=0;j<=n;j++)
			for(int k=0;k<=K;k++){
				dp[i][j][k][0]=dp[i][j][k][1]=0;
				opt[i][j][k][0]=opt[i][j][k][1]=node();
			}
	dp[0][0][0][0]=1;
	for(int i=0;i<150;i++)
		for(int j=0;j<=i&&j<=n;j++)
			for(int k=0;k<=K;k++)
				for(int op=0;op<2;op++)if(dp[i][j][k][op]){
					if(j<n){
						upd(i+1,0,k+i+1,op,node(i,j,k,op,0));
						upd(i+1,j+1,k+(j+1==n?n-1:i+1),op||j+1==n,node(i,j,k,op,1));
					}
					else{
						upd(i+1,0,k+i+1,op,node(i,j,k,op,0));
						upd(i+1,j,k+n-1,op||j==n,node(i,j,k,op,1));
					}
				}
	for(int i=0;i<=150;i++)
		for(int j=0;j<=i&&j<=n;j++)
			if(dp[i][j][K][1]){
				find(i,j,K,1);
				return;
			}
	cout<<"Impossible\n";
}
}
namespace subbf{
char ans[N];int len;
inline bool check(int m){
	if(m<n)return false;
	int res=0;bool ck=0;
	for(int i=1;i<=m;i++){
		h[i]=0;
		while(i+h[i]<=m&&h[i]<n&&t[i+h[i]]==s[h[i]+1])h[i]++;
		ck|=h[i]==n;
		res+=min(h[i],n-1);
		if(h[i]<n&&s[h[i]+1]=='1')
			res+=m-i+1-h[i];
	}
	if(ck&&res==K){
		if(len>m){
			len=m;
			for(int i=1;i<=len;i++)ans[i]=t[i];
		}
		return true;
	}
	return false;
}
inline void dfs(int x){
	if(x>1)check(x-1);
	if(x==16)return;
	t[x]='0',dfs(x+1);
	t[x]='1',dfs(x+1);
}
inline void work(){
	len=10000,dfs(1);
	if(len==10000)
		cout<<"Impossible\n";
	else{
		for(int i=1;i<=len;i++)
			cout<<ans[i];
		cout<<'\n';
	}
}
}
//struct node{
//	int i,j,k;bool c;
//	node(){i=j=k=0;}
//	node(int _i,int _j,int _k,bool _c){i=_i,j=_j,k=_k,c=_c;}
//};
//int nxt[N],sum[N],cnt[N];
//int f[305][N][M][2];node opt[305][N][M][2];
//inline void upd(int i,int j,int k,bool c,int val,const node &pre){
//	if(i<=300&&j<=n&&j<=i&&k<=K&&val<f[i][j][k][c])
//		f[i][j][k][c]=val,opt[i][j][k][c]=pre;
//}
void Solve(){
	cin>>n>>K;
	for(int i=1;i<=n;i++)cin>>s[i];
	s[n+1]='\0';
	if(*max_element(s+1,s+n+1)=='0'){
		sub0::work();
		return;
	}
	if(*min_element(s+1,s+n+1)=='1'){
		sub1::work();
		return;
	}
	subbf::work();
//	for(int i=1;i<=n;i++){
//		h[i]=0;
//		while(i+h[i]<=n&&s[i+h[i]]==s[h[i]+1])h[i]++;
//	}
//	for(int i=1;i<n;i++){
//		nxt[i]=sum[i]=cnt[i]=0;
//		for(int j=2;j<=i;j++)
//			if(j+h[j]>=)
//				
//	}
//	for(int i=0;i<=300;i++)
//		for(int j=0;j<=n;j++)
//			for(int k=0;k<=K;k++){
//				f[i][j][k][0]=f[i][j][k][1]=INF;
//				opt[i][j][k][0]=opt[i][j][k][1]=node();
//			}
//	for(int i=1;i<=300;i++)
//		f[i][0][0][0]=i;
//	for(int i=300;i>=1;i--){
//		for(int j=0;j<=n&&j<=i;j++){
//			if(0<j&&j<n){
//				for(int k=0;k<=K;k++){
//					if(f[i][j][k][0]){
//						upd(i,j+1,k,j+1==n,node(i,j,k,0));
//						upd(i-nxt[j]+1,j+1-nxt[j],k+sum[j],0,node(i,j,k,0));
//					}
//					if(f[i][j][k][1]){
//						upd(i,j+1,k,1,node(i,j,k,1));
//					}
//				}
//			}
//			else if(!j){
//				for(int k=0;k<=K;k++){
//					if(f[i][j][k][0]){
//						upd(i,j+1,k,0);
//						upd();
//					}
//					if(f[i][j][k][1]){
//						
//					}
//				}
//			}
//			else if(j==n){
//				for(int k=0;k<=K;k++)
//					if(f[i][j][k][1]){
//						
//					}
//			}
//		}
//	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int _id,_Test;cin>>_id>>_Test;
	while(_Test--)Solve();
	return 0;
}
