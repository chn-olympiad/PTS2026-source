#include<bits/stdc++.h>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf
#define mod 998244353
#define maxn 5005
#define int long long
#define pii std::pair<int,int>
#define pb push_back
#define fi first
#define se second
inline int qpow(int x,int y){
	int res=1;
	for(;y;y>>=1){
		if(y&1) res=res*x%mod;
		x=x*x%mod; 
	}
	return res;
} 
int C,T,n,inv[maxn];
std::vector<int> to[maxn];
struct info{
	int ls[maxn],len;
	info(){}
	info(int _l):len(_l){
		for(int i=0;i<=_l;i++) ls[i]=0; 
	}
	inline int operator [](int x){
		return ls[x];
	}
}f[maxn];
info operator *(info x,info y){
	info res(x.len+y.len);
	for(int i=0;i<=x.len;i++) for(int j=0;j<=y.len;j++){
		(res.ls[i+j]+=x.ls[i]*y.ls[j])%=mod;
	} 
	return res;
}
info operator /(info x,info y){
	int l1=y.len,l2=x.len-y.len,I=qpow(y[l1],mod-2);
	info res(l2);
	for(int i=0;i<=l2;i++){
		int tmp=0;
		for(int j=1;j<=std::min(l1,i);j++){
			(tmp+=y[l1-j]*res[l2-i+j])%=mod;
		}
		res.ls[l2-i]=(x[l1+l2-i]+mod-tmp)*I%mod;
	} 
	return res;
}
int siz[maxn],ans;
void dfs(int x,int fa){
	siz[x]=1;
	info g(0);g.ls[0]=1;
	for(int v:to[x]) if(v!=fa){
		dfs(v,x),siz[x]+=siz[v];
		cmax(f[x].len,f[v].len+1);
		g=g*f[v];
	}
	for(int v:to[x]) if(v!=fa){
		info tmp=g/f[v];
		int P=0;
		for(int i=1;i<=f[v].len;i++){
			int t=0;
			for(int j=0;j<=tmp.len;j++){
				int w=f[v][i]*i%mod*inv[i+j]%mod*tmp[j];
				(t+=w)%=mod;
			}
			(f[x].ls[i+1]+=t)%=mod,(P+=t)%=mod;
		}
		(ans+=(mod+1-P)*siz[v])%=mod; 
	}
	if(to[x].size()==1||n==1){
		f[x].len=1,f[x].ls[1]=1;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld",&n);
		for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
		for(int i=1,u,v;i<=n-1;i++){
			scanf("%lld%lld",&u,&v);
			to[u].pb(v),to[v].pb(u);
		}
		dfs(1,1);
		printf("%lld\n",ans);
		ans=0;
		for(int i=1;i<=n;i++){
			to[i].clear(),siz[i]=0;
			for(int j=0;j<=f[i].len;j++) f[i].ls[j]=0;
			f[i].len=0;
		}
	}
	return 0;
}
/*
9:30 Sub 1~10 
10:24 O(n^2)
*/

