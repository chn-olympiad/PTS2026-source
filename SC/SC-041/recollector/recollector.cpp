#include<bits/stdc++.h>
using namespace std;

ifstream fin("recollector.in");
ofstream fout("recollector.out");
#define cin fin
#define cout fout

const int N=5e3+5;
using i64=long long;
const i64 mod=998244353;

const int M=2e4+5;

i64 wnk[M],tot;

i64 qpow(i64 a,i64 b){
	i64 r=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1) r=r*a%mod;
	return r;
}

void init(){
	for(int i=1;i*2<M;i<<=1){
		i64 g=qpow(3,(mod-1)/(2*i)),gn=1;
		for(int j=0;j<i;++j)wnk[i+j]=gn,(gn*=g)%=mod;
	}
}

struct Poly{
	vector<i64> f;
	Poly& sub(int n){ return f.resize(n),*this; }
	Poly gsub(int n){ return Poly(*this).sub(n); }
	void NTT(){
		sub(tot);
		for(int mid=tot>>1;mid;mid>>=1)
			for(int i=0;i<tot;i+=mid<<1)
				for(int j=0;j<mid;++j){
					i64 x=f[i+j],y=f[mid+i+j];
					f[i+j]=(x+y)%mod;
					f[i+j+mid]=(x+mod-y)*wnk[j+mid]%mod;
				}
	}
	void INTT(){
		sub(tot);
		for(int mid=1;mid<tot;mid<<=1)
			for(int i=0;i<tot;i+=mid*2)
				for(int j=0;j<mid;++j){
					i64 x=f[i+j],y=f[i+j+mid]*wnk[j+mid]%mod;
					f[i+j]=(x+y)%mod,f[i+j+mid]=(x+mod-y)%mod;
				}
		reverse(f.begin()+1,f.begin()+tot);
		i64 inv=qpow(tot,mod-2);
		for(i64&v:f) (v*=inv)%=mod;
	}
	Poly& operator *= (Poly _){
		int m=f.size()+_.f.size()-1;
		tot=(1<<(__lg(m-1)+1));
		NTT(),_.NTT();
		for(int i=0;i<tot;++i) (f[i]*=_.f[i])%=mod;
		INTT();
		return sub(m);
	}
	Poly operator * (const Poly&_){
		return Poly(*this)*=_;
	}
	Poly operator * (const i64 x){
		Poly res(*this);
		for(i64&v:res.f) (v*=x)%=mod;
		return res;
	}
	Poly operator - (const Poly& _){
		Poly res(*this);
		res.sub(max(f.size(),_.f.size()));
		for(int i=0;i<_.f.size();++i) (res.f[i]+=mod-_.f[i])%=mod;
		return res;
	}
	Poly Inv(int n){
		Poly res={{qpow(f[0],mod-2)}};
		for(int i=1;i<n;i<<=1){
			Poly tmp=(res*gsub(i<<1)).sub(i<<1);
			res=res*2;
			res=res-tmp;
		}
		return res;
	}
	int rmv(){
		int c=0;
		for(int i=0;i<f.size();++i){
			if(f[i])break;
			++c;
		}
		f.erase(f.begin(),f.begin()+c);
		return c;
	}
} pre[N],suf[N],p[N];

int n,siz[N];
vector<int> E[N];

i64 ans,inv[N];

void dfs1(int u,int f){
	siz[u]=1;
	for(int v:E[u]) if(v!=f){
		dfs1(v,u);
		siz[u]+=siz[v];
	}
	for(auto i=E[u].begin();i!=E[u].end();++i)
		if(*i==f){
			E[u].erase(i);
			return;
		}
}

void dfs2(int u){
	int mx=2;
	for(int v:E[u]){
		dfs2(v);
		mx=max<int>(mx,p[v].f.size()+1);
	}
	p[u].sub(mx);
	if(E[u].size()>1){
		for(auto i=E[u].begin();i!=E[u].end();++i){
			if(i==E[u].begin()) pre[*i]=p[*i];
			else pre[*i]=pre[*prev(i)]*p[*i];
		}
		for(auto i=E[u].end();i!=E[u].begin();--i){
			auto j=prev(i);
			if(i==E[u].end()) suf[*j]=p[*j];
			else suf[*j]=suf[*i]*p[*j];
		}
		for(auto i=E[u].begin();i!=E[u].end();++i){
			Poly f;
			if(i==E[u].begin()) f=suf[*next(i)];
			else if(next(i)==E[u].end()) f=pre[*prev(i)];
			else f=pre[*prev(i)]*suf[*next(i)];
			for(int j=1;j<p[*i].f.size();++j)
				(p[*i].f[j]*=j)%=mod;
			Poly g=f*p[*i];
			i64 pp=1;
			for(int j=1;j<g.f.size();++j)
				(pp+=mod-g.f[j]*inv[j]%mod)%=mod;
			(ans+=pp*siz[*i]%mod)%=mod;
			for(int j=1;j<p[*i].f.size();++j){
				for(int s=0;s<f.f.size();++s){
					(p[u].f[j+1]+=p[*i].f[j]*f.f[s]%mod*inv[s+j]%mod)%=mod;
				}
			}
		}
	} else if(!E[u].size()) p[u].f[1]=1;
	else {
		for(int j=1;j<p[u].f.size();++j) p[u].f[j]=p[E[u][0]].f[j-1];
	}
}

void work(){
	cin>>n;
	for(int i=1;i<=n;++i){
		E[i].clear(),inv[i]=qpow(i,mod-2);
		pre[i].f.clear();
		suf[i].f.clear();
		p[i].f.clear();
	}
	for(int i=1;i<n;++i){
		int u,v; cin>>u>>v;
		E[u].push_back(v);
		E[v].push_back(u);
	}
	ans=0;
	dfs1(1,0);
	dfs2(1);
	cout<<ans<<"\n";
}

signed main(){
	init();
	int sid,T;
	for(cin>>sid>>T;T--;work());
	return 0;
}

struct Code{
	Code(){ ios::sync_with_stdio(0),cin.tie(0),cout.tie(0); }
	~Code(){ cout.flush(); }
};