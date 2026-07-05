//zhe me niu,bao li si chong xun huan zen me shi jun tan O(n^2)
#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;
typedef unsigned ui;
#define gc getchar()
#define pc(x) putchar(x)
inline int rd(){int x=0;char c=gc;while(c<48||c>57) c=gc;while(c>47&&c<58) x=(x<<3)+(x<<1)+(c^48),c=gc;return x;}
inline void ot(int x){if(x>9) ot(x/10),pc((x%10)^48);else pc(x^48);}
const ui mod=998244353,R=998244351;
int c,t;
ui n,u,v,ans,_[10009],inv[10009],fa[5009],sz[5009],h[5009],F[5009],G[5009],H[5009],q[5009],p[5009][5009];
bool vst[5009];
vector<int> a[5009];
inline ll W(ll a,ll b){return !b?1:b==1?a:b&1?W(a*a%mod,b>>1)*a%mod:W(a*a%mod,b>>1);}
void dfs(int x){
	h[x]=1,sz[x]=1,vst[x]=1;
	bool flag=0;
	for(int &i:a[x]) if(!vst[i]) fa[i]=x,dfs(i),h[x]=max(h[x],h[i]+1),flag=1,sz[x]+=sz[i];
	//cout<<"s "<<x<<" "<<sz[x]<<"\n";
	//cout<<"h "<<x<<" "<<h[x]<<"\n";
	if(!flag){p[x][1]=1;return;}
	int L=0;
	memset(F,0,sizeof(F)),F[0]=1;
	for(int &i:a[x]) if(i!=fa[x]){
		memset(G,0,sizeof(G));
		//cout<<"P "<<i<<" ";for(int k=1;k<=h[i];++k) cout<<p[i][k]<<" ";cout<<"\n";
		for(int k=1;k<=h[i];++k) if(p[i][k]) for(int j=0;j<=L;++j) G[k+j]=(G[k+j]+p[i][k]*(ll)F[j])%mod;
		memcpy(F,G,sizeof(G)),L+=h[i];
	}//cout<<"F "<<x<<" ";for(int i=0;i<=L;++i) cout<<F[i]<<" ";cout<<"\n";
	for(int &i:a[x]) if(i!=fa[x]){
		int o=L-h[i],w=h[i];//cout<<"w "<<i<<" "<<w<<"; "<<flush;
		while(p[i][w]==0) /*cout<<"fail "<<i<<" "<<w<<flush<<" "<<p[i][w]<<"; "<<flush,*/--w;
		//cout<<p[i][w]<<" ";
		ui r=W(p[i][w],R);//cout<<"R "<<i<<" "<<w<<" "<<p[i][w]<<" "<<r<<"\n";
		memset(G,0,sizeof(G)),memcpy(H,F,sizeof(F));
		for(int j=o;~j;--j) if(H[j+w]){
			G[j]=r*(ll)H[j+w]%mod;
			for(int k=0;k<=w;++k) H[j+k]+=mod-G[j]*(ll)p[i][k]%mod,H[j+k]>=mod&&(H[j+k]-=mod);
		}//cout<<"G "<<i<<" ";for(int k=0;k<=o;++k) cout<<G[k]<<" ";cout<<"\n";
		for(int k=0;k<=w;++k) if(p[i][k]) for(int f=0;f<=o;++f) p[x][k+1]=(p[x][k+1]+k*(ll)p[i][k]%mod*inv[k+f]%mod*G[f])%mod;
		for(int k=0;k<=w;++k) if(p[i][k]) for(int f=0;f<=o;++f) q[i]=(q[i]+p[i][k]*(ll)k%mod*inv[k+f]%mod*G[f])%mod;
	}
	//cout<<"p "<<x<<" ";for(int k=0;k<=h[x];++k) cout<<p[x][k]<<" ";cout<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	c=rd(),t=rd();
	_[0]=1;
	for(int i=1;i<=10000;++i) _[i]=_[i-1]*(ll)i%mod;
	inv[10000]=W(_[10000],R);
	for(int i=10000;i;--i) inv[i-1]=inv[i]*(ll)i%mod;
	for(int i=1;i<=10000;++i) inv[i]=inv[i]*(ll)_[i-1]%mod;
	while(t--){
		n=rd(),memset(p,0,sizeof(p)),memset(h,0,sizeof(h)),memset(fa,0,sizeof(fa)),memset(sz,0,sizeof(sz)),memset(q,0,sizeof(q)),memset(vst,0,sizeof(vst));
		for(int i=1;i<=n;++i) a[i].clear();
		for(int i=1;i<n;++i) cin>>u>>v,a[u].push_back(v),a[v].push_back(u);
		dfs(1),ans=0;
		for(int i=2;i<=n;++i) /*cout<<mod+1-q[i]<<" ",*/ans=(ans+(mod+1-q[i])*(ll)sz[i])%mod;
		ot(ans),pc('\n');
	}
	return 0;
}