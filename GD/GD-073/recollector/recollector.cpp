#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std; bool MEM;
using ll=long long; using ld=long double;
using pii=pair<int,int>; using pll=pair<ll,ll>;
const int I=1e9;
const ll J=1e18,N=5007,P=998244353;
ll qp(ll x,ll y=P-2) { return y?(y&1?x:1)*qp(x*x%P,y>>1)%P:1; }
ll type,n,sz[N],ml[N],dep[N],p,inv[N];
pll dp[N][N],tmp[20][N],pd[N],pp[N],dd[N]; ll st[N],tp;
vector<ll> e[N];
pll operator + (pll x,pll y) { return {(x.fi+y.fi)%P,(x.se+y.se)%P}; }
pll mrg(pll x,pll y) { return {x.fi*y.fi%P,(x.fi*y.se+x.se*y.fi)%P}; }
inline void dac(ll l,ll r,ll c=0,ll d=0) {
//	printf("dac %lld %lld\n",l,r);
//	for (ll j=0;j<=c;j++) printf(" %lld %lld |",pd[j].fi,pd[j].se); printf("\n");
	if (l==r) {
		ll i=st[l];
//		printf("dac %lld   %lld %lld\n",i,c,d);
		for (ll j=c;~j;j--) if (pd[j].fi||pd[j].se) for (ll k=ml[i];k;k--) {
			pll w=mrg(pd[j],dp[i][k]); ll pr=k*inv[j+k]%P;
//			printf("   %lld %lld %lld\n",j,k,pr);
			(w.se+=(sz[p]-1-sz[i])*w.fi)%=P;
			(w.fi*=pr)%=P,(w.se*=pr)%=P;
//			printf("    %lld %lld\n",w.fi,w.se);
			dd[k+1]=dd[k+1]+w;
		}
		return;
	}
	ll mid=l+r>>1,nc=0;
	for (ll i=0;i<=c;i++) tmp[d][i]=pd[i]; nc=c;
	for (ll ii=r;ii>mid;ii--) { ll i=st[ii];
		for (ll j=nc;~j;j--) for (ll k=ml[i];k;k--) {
			pp[j+k]=pp[j+k]+mrg(pd[j],dp[i][k]);
		}
		nc+=ml[i];
		for (ll j=0;j<=nc;j++) pd[j]=pp[j],pp[j]={0,0};
	}
	dac(l,mid,nc,d+1);
	for (ll i=0;i<=nc;i++) pd[i]=tmp[d][i]; nc=c;
	for (ll ii=l;ii<=mid;ii++) { ll i=st[ii];
		for (ll j=nc;~j;j--) for (ll k=ml[i];k;k--) {
			pp[j+k]=pp[j+k]+mrg(pd[j],dp[i][k]);
		}
		nc+=ml[i];
		for (ll j=0;j<=nc;j++) pd[j]=pp[j],pp[j]={0,0};
	}
	dac(mid+1,r,nc,d+1);
}
void dfs(ll p,ll f) {
	sz[p]=1,ml[p]=1;
	if (e[p].size()-!!f==0) {
		dp[p][1]={1,0};
	}
	else {
		ll sum=0;
		for (ll i:e[p]) if (i!=f) dep[i]=dep[p]+1,dfs(i,p),ml[p]=max(ml[p],ml[i]+1),sz[p]+=sz[i];
		tp=0; for (ll i:e[p]) if (i!=f) st[++tp]=i;
		for (ll i=0;i<=sz[p];i++) dd[i]=pd[i]={0,0}; pd[0]={1,0}; ::p=p;
		dac(1,tp);
		for (ll i=1;i<=ml[p];i++) dp[p][i]=dd[i];
	}
//	printf("%lld: ",p);
//	for (ll i=1;i<=ml[p];i++) printf("%lld %lld | ",dp[p][i].fi,dp[p][i].se); printf("\n");
}
void mian() {
	scanf("%lld",&n);
	for (ll i=1;i<=n;i++) {
		e[i].clear();
		for (ll j=1;j<=n;j++) dp[i][j]={0,0};
	}
	for (ll i=1,x,y;i<n;i++) scanf("%lld%lld",&x,&y),e[x].pb(y),e[y].pb(x);
	dfs(1,0);
	ll ans=0;
	for (ll i=1;i<=ml[1];i++) (ans+=dp[1][i].se)%=P;
	cout<<ans<<"\n";
//	printf("%lld\n",(5*qp(4)%P+2+13*qp(5)%P)%P);
}
bool ORY; int main() {
	for (ll i=1;i<N;i++) inv[i]=qp(i);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t; for (scanf("%lld%d",&type,&t);t--;)
	mian();
	cerr<<"\n"<<abs(&MEM-&ORY)/1048576<<"MB";
	return 0;
}
/*
期望题啊。
给一种重链剖分算法
大概是按照儿子的重链长度带权随机选重儿子
要求所有点到根的路径的轻边数量的期望之和
跟和的期望是同一个东西吗？好像是的。 
反正是每条轻边会贡献一个 sz_i
换成重边贡献最后减掉。 
n<=5000，1.5s 
 
那是不是直接 DP 状物
dp_{i,j} 表示 i 子树里重链长度为 j 的概率和答案期望。 
做一个树形背包得到重链长度之和为每个值的情况
对于每个情况我们需要求 dp_{v,l_i} 与 sz_i*l_i 之和
容易做。O(n^2)
但是这不是答案。
答案的话就是每次确定一个点的重链情况的时候，给子树里所有的期望 +1，否则不加 
ok O(tn^2)
直接写。

其实有点小问题
这里期望和概率同时定义的情况下期望是什么意思？ 
可能这里的答案期望要定义成，在这部分概率中每个点的答案贡献
因为实际上这里只出现过 dp 值的线性组合，所以可能无太大所谓？ 

诶不对
这玩意没转移到 dp[p][j] 的值上

如果做个退一背包会发生什么
那复杂度肯定就不对了，但是先想一想罢
诶，复杂度好像还是对的？
因为组合意义相当于选不同子树里的两个点，显然只有 O(n^2) 对
但是这不是退一背包，一个点可能有一堆转移方案。。

会不会有什么长剖复杂度被我分析成树上背包复杂度了？

+ 这个分母有 sum l 的概率能不能用组合意义拆掉？
我们看作每次是 p 在儿子的重链里面选一个点
然后把那条重链给传上去
维护 dp_{i,j} 表示 i 的重链长度为 j，这种情况的选点方案数以及每种方案当前的贡献和
答案要除掉选点方案数之和。

好像，不能直接用组合意义。 
因为每个方案出现的概率并不相同。
时间真不多了。要不还是退而求其次一下。
我们知道这种背包有一种分治求法，是带 log 的
写一个这个东西吧。
可能可以靠着常数小多冲过去一些东西。 

过大样例了
 
*/
