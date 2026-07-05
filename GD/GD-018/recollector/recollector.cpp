#include<bits/stdc++.h>
using namespace std;
#define fin(x) (freopen(#x".in","r",stdin),0)
#define fout(x) (freopen(#x".out","w",stdout),0)
#define file(x) (fin(x),fout(x))
#define ll long long
#define int ll
inline ll read(){
	ll x=0;char c=getchar();
	while(c<48)c=getchar();
	while(c>47)x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return x;
}
inline void write(ll x){
	if(x>9)write(x/10);
	putchar(x%10|48);
}
//332748118
const int mod=998244353;
int rev[10005];
ll fp(ll a,ll b,const ll mod=998244353){
	ll ans=1;
	while(b){
		if(b&1)(ans*=a)%=mod;
		(a*=a)%=mod;
		b>>=1;
	}
	return ans;
}
void print(signed* A,int N){
	for(int i=0;i<1<<N;i++)cerr<<A[i]<<' ';cerr<<'\n';
}
inline void NTT(signed *A,signed *B,int n,const int mod=998244353,const int g=3){
	for(int i=1;i<1<<n;i++)rev[i]=rev[i>>1]>>1|(i&1)<<n-1;
	for(int i=1;i<1<<n;i++)B[i]=A[i];
	for(int i=1;i<1<<n;i++)if(i<rev[i])swap(B[i],B[rev[i]]);
	for(int d=2;d<=1<<n;d<<=1){
		int w=fp(g,mod/d,mod);
		for(int l=0;l<1<<n;l+=d){
			for(int p=l,k=1;p<l+(d>>1);p++,(k*=w)%=mod){
				int x=B[p],y=k*B[p+(d>>1)]%mod;
				B[p]=(x+y)%mod;
				B[p+(d>>1)]=(x-y+mod)%mod;
			}
		}
	}
}
inline void iNTT(signed *A,signed *B,int n,const int mod=998244353,const int ig=332748118){
	for(int i=1;i<1<<n;i++)rev[i]=rev[i>>1]>>1|(i&1)<<n-1;
	for(int i=1;i<1<<n;i++)B[i]=A[i];
	for(int i=1;i<1<<n;i++)if(i<rev[i])swap(B[i],B[rev[i]]);
	for(int d=2;d<=1<<n;d<<=1){
		int w=fp(ig,mod/d,mod);
		for(int l=0;l<1<<n;l+=d){
			for(int p=l,k=1;p<l+(d>>1);p++,(k*=w)%=mod){
				int x=B[p],y=k*B[p+(d>>1)]%mod;
				B[p]=(x+y)%mod;
				B[p+(d>>1)]=(x-y+mod)%mod;
			}
		}
	}
	int inv=fp(1<<n,mod-2,mod);
	for(int i=0;i<1<<n;i++)B[i]=((ll)B[i]*inv)%mod;
}
inline void mul(signed *A,signed *B,signed *C,int n,const int mod=998244353){
	for(int i=0;i<1<<n;i++)C[i]=(ll)A[i]*B[i]%mod;
}
int xxx=file(recollector);
//int xxx=fin(recollector1);
int cid=read(),T=read(),n,ans;
int inv[20005];
signed K[14][20005];
basic_string<int>G[5005];
int sz[5005],len[5005],slen[5005];
signed f[5005][8200],g[5005][8200],spp[5005][8200],sps[5005][8200],spn[8200];
void dfs(int x,int fa=0){
	sz[x]=1;len[x]=1;slen[x]=0;
	for(int t:G[x])if(t^fa){
		dfs(t,x);
		sz[x]+=sz[t];
		len[x]=max(len[x],len[t]+1);
		slen[x]+=len[t];
	}
}
void solve(int x,int fa=0){
	basic_string<int>son;
	for(int t:G[x])if(t^fa){
		solve(t,x);
		son+=t;
	}
	int S=son.size(),N=__lg(slen[x])+1;
	for(int i=0;i<1<<N;i++)spp[0][i]=sps[S][i]=1;
	for(int i=1;i<=S;i++)mul(spp[i-1],g[son[i-1]],spp[i],N);
	for(int i=S;i;i--)mul(sps[i],g[son[i-1]],sps[i-1],N);
	for(int i=0;i<S;i++){
		mul(spp[i],sps[i+1],spn,N);
		mul(spn,K[N],spn,N);
		iNTT(spn,spn,N);
//		cerr<<son[i]<<"->"<<x<<"\n";
//		print(spn,N);
		for(int l=1;l<=len[son[i]];l++){
			f[x][l+1]=((ll)f[son[i]][l]*spn[(1<<N)-l]%mod*l+f[x][l+1])%mod;
			(ans+=sz[son[i]]*f[son[i]][l]%mod*spn[(1<<N)-l]%mod*l)%=mod;
		}
	}
	if(!S)f[x][1]=1;
	NTT(f[x],g[x],__lg(slen[fa])+1);
	ans=(ans-sz[x]+mod+1)%mod;
}
signed main(){
	for(int i=1;i<=20000;i++)inv[i]=i==1?1:mod-(mod/i)*inv[mod%i]%mod;
	for(int N=1;N<=13;N++){
		for(int i=0;i<1<<N;i++)K[N][i]=inv[(1<<N)-i];
		NTT(K[N],K[N],N);
	}
	while(T--){
		memset(f,0,sizeof f);
		memset(g,0,sizeof g);
		n=read();ans=0;
		for(int i=1;i<=n;i++)G[i].clear();
		for(int i=1;i<n;i++){
			int x=read(),y=read();
			G[x]+=y;
			G[y]+=x;
		}
		dfs(1);
		solve(1);
		write((mod-ans)%mod);putchar(10);
	}
//	cerr<<clock();
}
