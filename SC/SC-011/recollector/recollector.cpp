#include<bits/stdc++.h>

using namespace std;

const int mod=998244353,N=5010;
struct modint{
	int val;modint():val(0){;}
	inline int norm(int x){return x<0?x+mod:x;}
	inline int Mod(int x){return x>=mod?x-mod:x;}
	modint(int x):val(norm(x)){;}
	modint(long long x):val(norm(x%mod)){;}
	modint operator -(){return modint(-val);}
	modint operator +=(modint t){return val=Mod(val+t.val),*this;}
	modint operator -=(modint t){return val=norm(val-t.val)%mod,*this;}
	modint operator *=(modint t){return val=(1ll*val*t.val)%mod,*this;}
	modint operator +(modint t)const{return modint(*this)+=t;}
	modint operator -(modint t)const{return modint(*this)-=t;}
	modint operator *(modint t)const{return modint(*this)*=t;}
	friend ostream& operator <<(ostream& o,modint z){return o<<z.val;}
}f[N][N],dp[N],ans,frac[N],inv[N],res,pre[N][N],suf[N][N];
int n,siz[N],sz[N],pos[N],psz[N],ssz[N];basic_string < int > v[N];

inline modint expow(modint x,int y){modint res=1;for(;y;y>>=1,x*=x) if(y&1) res*=x;return res;}
inline void init(int n=5001){
	frac[0]=inv[0]=1;for(int i=1;i<=n;++i) frac[i]=frac[i-1]*i;
	inv[n]=expow(frac[n],mod-2);for(int i=n-1;i;--i) inv[i]=inv[i+1]*(i+1);
	for(int i=1;i<=n;++i) inv[i]*=frac[i-1];
}
void dfs(int x,int y){
	sz[x]=1;siz[x]=1;
	if(y&&(int)v[x].size()==1){//leaf
		f[x][1]=1;return ; 
	}
	for(int i:v[x]) if(i!=y) dfs(i,x),siz[x]=max(siz[x],siz[i]+1),sz[x]+=sz[i],res+=sz[i];
	int sum=0,C=0;pre[0][0]=1;
	for(int i:v[x])if(i!=y){
		pos[i]=++C;
		for(int j=1;j<=siz[i];++j) for(int k=0;k<=sum;++k) pre[C][j+k]+=pre[C-1][k]*f[i][j];
		psz[C]=sum+=siz[i];
	}
	reverse(v[x].begin(),v[x].end());
	suf[C+1][0]=1;sum=0;
	for(int i:v[x])if(i!=y){
		int C=pos[i];for(int j=1;j<=siz[i];++j) for(int k=0;k<=sum;++k) suf[C][j+k]+=suf[C+1][k]*f[i][j];
		ssz[C]=sum+=siz[i];
	}
	psz[0]=ssz[C+1]=0;
	reverse(v[x].begin(),v[x].end());
	for(int i:v[x])if(i!=y){
		int C=pos[i];
		for(int j=0;j<=psz[C-1];++j) for(int k=0;k<=ssz[C+1];++k) dp[j+k]+=pre[C-1][j]*suf[C+1][k];
		for(int k=1;k<=siz[i];++k){
			modint tmp=f[i][k]*k,tp=tmp*sz[i];
			for(int j=0;j<=sum-siz[i];++j) {
				ans+=inv[j+k]*dp[j]*tp;
				f[x][k+1]+=dp[j]*tmp*inv[j+k];
			}
		}
		for(int j=0;j<=sum-siz[i];++j) dp[j]=0;
	}
	for(int i=0;i<=C+1;++i){
		for(int j=0;j<=psz[i];++j) pre[i][j]=0;
		for(int j=0;j<=ssz[i];++j) suf[i][j]=0;
	}
}

void work(){
	cin>>n;for(int i=1,x,y;i<n;++i){cin>>x>>y;v[x]+=y;v[y]+=x;}
	dfs(1,0);cout << res-ans << '\n';
	res=ans=0;for(int i=0;i<=n;++i) v[i].clear();
	for(int i=1;i<=n;++i) for(int j=0;j<=n;++j) f[i][j]=0;
}

int main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	init();int cas,T;cin>>cas>>T;while(T--) work();
	return 0;
}
/*
	上界是 sum_len 所以常数比较小。
	感觉至少有一半的常熟吧。 
*/