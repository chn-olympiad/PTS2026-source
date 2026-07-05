#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define _rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=5005;
const int mod=998244353;
int __,_,n,sz[N],u,to;
vector<int> v[N];
int p[N][N],dp[N][N],s[N][N],d[N][N],tmp[N],szs[N],szd[N],dps[N][N],dpd[N][N],tmp2[N],iv[N];
inline void ckadd(int& x,ll y){y%=mod,x=(x+y);x-=(x>=mod)?mod:0;}
inline int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=1ll*res*x%mod;
		x=1ll*x*x%mod,y>>=1;
	}
	return res;
}
inline void dfs(int x,int fa){
	sz[x]=1;
	vector<int> arr;
	for(int& to:v[x]) if(to!=fa) dfs(to,x),sz[x]+=sz[to],arr.push_back(to);
	if(arr.empty()) return p[x][1]=1,void();
	int m=(int)arr.size();
	//Prefix Sum
	rep(o,1,sz[arr[0]]) s[arr[0]][o]=p[arr[0]][o],dps[arr[0]][o]=dp[arr[0]][o];
	int lst=arr[0],sum=sz[arr[0]];
	szs[lst]=sum;
	rep(i,1,m-1){
		int to=arr[i];
		rep(o1,1,sum) rep(o2,1,sz[to]){
			ckadd(s[to][o1+o2],1ll*s[lst][o1]*p[to][o2]);
			ckadd(dps[to][o1+o2],1ll*dps[lst][o1]*p[to][o2]+1ll*s[lst][o1]*dp[to][o2]);
		}
		sum+=sz[to],szs[to]=sum,lst=to;
	}
	//Suffix Sum
	rep(o,1,sz[arr[m-1]]) d[arr[m-1]][o]=p[arr[m-1]][o],dpd[arr[m-1]][o]=dp[arr[m-1]][o];
	lst=arr[m-1],sum=sz[arr[m-1]];
	szd[lst]=sum;
	_rep(i,m-2,0){
		int to=arr[i];
		rep(o1,1,sum) rep(o2,1,sz[to]){
			ckadd(d[to][o1+o2],1ll*d[lst][o1]*p[to][o2]);
			ckadd(dpd[to][o1+o2],1ll*dpd[lst][o1]*p[to][o2]+1ll*d[lst][o1]*dp[to][o2]);
		}
		sum+=sz[to],szd[to]=sum,lst=to;
	}
	//DP[x] & P[x]
	rep(i,0,m-1){
		int cur,to=arr[i],nxt=arr[i+1],lst=arr[i-1];
		if(i==0 && i==m-1){
			rep(o,1,sz[to]) dp[x][o+1]=dp[to][o],p[x][o+1]=p[to][o];
			continue;
		}
		if(i==0){
			cur=szd[nxt];
			rep(o,1,szd[nxt]) tmp[o]=d[nxt][o],tmp2[o]=dpd[nxt][o];
		}else if(i==m-1){
			cur=szs[lst];
			rep(o,1,szs[lst]) tmp[o]=s[lst][o],tmp2[o]=dps[lst][o];
		}else{
			cur=szs[lst]+szd[nxt];
			rep(o,1,cur) tmp[o]=tmp2[o]=0;
			rep(o1,1,szs[lst]) if(s[lst][o1]) rep(o2,1,szd[nxt]) if(d[nxt][o2]){
				ckadd(tmp[o1+o2],1ll*s[lst][o1]*d[nxt][o2]);
				ckadd(tmp2[o1+o2],1ll*dps[lst][o1]*d[nxt][o2]+1ll*s[lst][o1]*dpd[nxt][o2]);
			}
		}
		rep(o1,1,cur) if(tmp[o1]) rep(o2,1,sz[to]) if(p[to][o2]){
			int res=1ll*tmp[o1]*p[to][o2]%mod,nv=tmp2[o1];
			ckadd(nv,1ll*(szs[arr[m-1]]-sz[to])*tmp[o1]);
			int ch=1ll*o2*iv[o1+o2]%mod,val=(1ll*nv*p[to][o2]+1ll*tmp[o1]*dp[to][o2])%mod;
			// printf("! %d,%d,%lld(p = %lld), others,%d,%lld(p = %lld), %lld,%lld\n",to,o2,dp[to][o2],p[to][o2],o1,nv,tmp[o1],ch,val);
			ckadd(dp[x][o2+1],1ll*val*ch);
			ckadd(p[x][o2+1],1ll*res*ch);
		}
	}
	// rep(i,1,sz[x]) printf("%d %d %lld %lld\n",x,i,p[x][i],dp[x][i]);
}
inline void solve(){
	 scanf("%d",&n);
	 rep(i,1,n-1) iv[i]=qpow(i,mod-2);
	 rep(i,2,n) scanf("%d%d",&u,&to),v[u].push_back(to),v[to].push_back(u);
	 dfs(1,0);
	 int ans=0;
	 rep(i,1,n) ckadd(ans,dp[1][i]);
	 printf("%d\n",ans);
	 rep(i,1,n){
		 rep(o,1,n) dp[i][o]=s[i][o]=d[i][o]=p[i][o]=dps[i][o]=dpd[i][o]=0;
		 v[i].clear();
	 }
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&__,&_);
	while(_--) solve();
	return 0;
}
