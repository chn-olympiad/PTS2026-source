#include<cstdio>
#include<vector>
typedef long long ll;
const ll N=1e6+5,MOD=998244353;
ll c,t;
ll n;
struct node{
	ll nxt,v;
}s[N];
ll p[N],slen;
void push(ll u,ll v){
	s[++slen]={p[u],v};
	p[u]=slen;
	return ;
}

ll top[N];

ll siz[N];
ll sum;
std::vector<ll > P[N],H[N],T;
ll ksm(ll x,ll k){
	ll t=1;
	while(k){
		if(k&1) (t*=x)%=MOD;
		(x*=x)%=MOD;
		k>>=1;
	}return t;
}
void mul(const std::vector<ll > &a, const std::vector<ll > &b,
	std::vector<ll > &t){
	t.clear();
	t.resize(a.size()+b.size()-1);
	for(int i=0;i<(int )a.size();++i)
	for(int j=0;j<(int )b.size();++j)
		(t[i+j]+=a[i]*b[j])%=MOD;
	return ;
}
void dev(const std::vector<ll > &_a, const std::vector<ll > &b,
	std::vector<ll > &t){
	std::vector<ll > a=_a;
	// 保证最高项不为 0 
	t.clear();
	t.resize(a.size()-b.size()+1);
	ll bb=ksm(b.back(),MOD-2);
	for(int i=(int )a.size()-1;i>=(int )b.size()-1;--i){
		ll r=a[i]*bb%MOD;
		t[i-b.size()+1]=r;
//		printf("%lld\n", i-b.size()+1);
		for(int j=0;j<(int )b.size();++j){
			(a[i-b.size()+j+1]-=r*b[j])%=MOD;
//			printf("%lld\n", i-b.size()+j+1);
		}
	}
	return ;
}
void dfs(ll x,ll fa){
	P[x].clear(),H[x].clear();
	siz[x]=1;
	H[x].push_back(1);
	for(ll i=p[x];i;i=s[i].nxt) if(s[i].v!=fa){
		dfs(s[i].v,x);
		siz[x]+=siz[s[i].v];
		mul(H[x],P[s[i].v],T);
		H[x]=T;
	}if(siz[x]==1){
		P[x].push_back(0);
		P[x].push_back(1);
		return ;
	}
	P[x].resize(siz[x]+1);
	
	for(ll i=p[x];i;i=s[i].nxt) if(s[i].v!=fa){
		dev(H[x],P[s[i].v],T);
		H[x]=T;
		while(!H[x].back()) H[x].pop_back();
//		printf("%lld->%lld\n", x, s[i].v);
//		for(ll o:H[x]) printf("%lld ", o);
//		puts("");
		for(int a=0;a<(int )H[x].size();++a){
			for(int b=0;b<(int )P[s[i].v].size();++b){
				ll use=H[x][a]*P[s[i].v][b]%MOD*b%MOD*ksm(a+b,MOD-2)%MOD;
				(P[x][b+1]+=use)%=MOD;
				(top[s[i].v]-=use)%=MOD;
			}
		}
		mul(H[x],P[s[i].v],T);
		H[x]=T;
		P[s[i].v].clear();
	}while(!P[x].back()) P[x].pop_back();
	H[x].clear();
//	printf("x:%lld\n", x);
//	for(ll i:H[x]) printf("%lld ", i);
//	puts("");
//	for(ll i:P[x]) printf("%lld ", i);
//	puts("");
	return ;
}
void answer(int x,int fa){
	(sum+=top[x])%=MOD;
	for(int i=p[x];i;i=s[i].nxt) if(s[i].v!=fa){
		(top[s[i].v]+=top[x])%=MOD;
		answer(s[i].v,x);
	}return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld", &c, &t);
	while(t--){
		sum=0;
		scanf("%lld", &n);
		for(ll i=1;i<=n;++i) p[i]=0;
		slen=0;
		for(ll i=1,u,v;i<n;++i){
			scanf("%lld%lld", &u, &v);
			push(u,v);
			push(v,u);
		}for(int i=2;i<=n;++i) top[i]=1;
		dfs(1,0);
//		for(int i=1;i<=n;++i){
//			printf("%d:%lld\n", i,  top[i]);
//		}
		answer(1,0);
		printf("%lld\n", (sum+MOD)%MOD);
	}
	return 0;
}