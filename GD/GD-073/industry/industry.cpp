#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std; bool MEM;
using ll=long long; using ld=long double;
using ull=unsigned long long; 
using pii=pair<int,int>; using pll=pair<ll,ll>;
const int I=1e9,N=1e5+7,M=2e5+7;
const ll J=1e18;
ull xox(ull x) { return x^=J/10,x^=x<<6,x^=x>>8,x^=x<<9,x^=J/10; }
int type,n,m,q;
vector<int> e[N],e2[N];
vector<pii> e1[N],e3[N];
namespace L {
	int hs[N],sz[N],fa[N],dep[N],tp[N],cnn,dfn[N],co[N],dfm[N];
	void dfs(int p,int f) {
		sz[p]=1,hs[p]=0,fa[p]=f,dep[p]=dep[f]+1;
		for (int i:e[p]) if (i!=f) {
			dfs(i,p);
			if (sz[i]>sz[hs[p]]) hs[p]=i;
		}
	}
	void dfs1(int p,int f,int top) {
		dfn[p]=++cnn,co[cnn]=p,tp[p]=top;
		if (hs[p]) dfs1(hs[p],p,top);
		for (int i:e[p]) if (i!=f&&i!=hs[p]) dfs1(i,p,i);
		dfm[p]=cnn;
	}
	void mian() { dfs(1,0),dfs1(1,0,1); }
	int lca(int x,int y) {
		while (tp[x]!=tp[y]) {
			if (dep[tp[x]]<dep[tp[y]]) swap(x,y);
			x=fa[tp[x]];
		}
		return dep[x]<=dep[y]?x:y;
	}
	int dis(int x,int y) { return dep[x]+dep[y]-dep[lca(x,y)]*2; }
}
namespace solve1 {
	int rt;
	int cal(int p,int x) {
		if (p==rt) return x==p?1:2;
		else return x==p?1:x==rt?2:3;
	}
	void mian() {
		for (int i=1;i<=n;i++) if (e[i].size()==n-1) { rt=i; break; }
		for (int o=1,x,y,ox,oy,r;o<=q;o++) {
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			vector<int> v; int res=0;
			if (x==y) v.pb(x);
			else if (x==rt||y==rt) v.pb(x),v.pb(y);
			else v.pb(x),v.pb(rt),v.pb(y);
			for (int i:v) for (int j:v) if ((ox||i==x)&&(oy||j==y)) {
				res+=cal(i,j)<=r;
			}
			cout<<res<<"\n";
		}
	}
}
namespace solve2 {
	ull dp[N],pd[N];
	ll val[N];
	map<ull,int> mp;
	void dfs(int p,int f) {
		dp[p]=1;
		for (int i:e[p]) if (i!=f) dfs(i,p),dp[p]+=xox(dp[i]);
	}
	void dfs1(int p,int f) {
		pd[p]=1;
		for (int i:e[p]) {
			if (i!=f) pd[p]+=xox(dp[i]);
			else pd[p]+=xox(pd[i]);
		}
		for (int i:e[p]) if (i!=f) pd[p]-=xox(dp[i]),dfs1(i,p),pd[p]+=xox(dp[i]); 
		mp[pd[p]]++;
	}
	void dfs2(int p,int f) {
		val[p]=val[f]+mp[pd[p]];
		for (int i:e[p]) if (i!=f) dfs2(i,p);
	}
	void mian() {
//		dfs(1,0),dfs1(1,0),dfs2(1,0); 
		for (int o=1,x,y,ox,oy,r;o<=q;o++) {
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			if (!ox&&!oy) cout<<(x==y)<<"\n";
			else if (!ox&&oy) cout<<"1\n";
			else if (ox&&!oy) cout<<"1\n";
			else {
				cout<<L::dis(x,y)+1<<"\n";
			}
		}
	}
}
pii fb[M];
void dfs(int p,int f) {
	for (pii &i:e1[p]) {
		if (i.fi!=f) {
			if (i.se&1) i.se^=1;
			dfs(i.fi,p);
			e3[p].pb(i);
		}
		else {
			if (i.se&1^1) i.se^=1;
			fb[p]=i;
		}
	}
	sort(e3[p].begin(),e3[p].end(),[&](pii x,pii y){return L::dfn[x.fi]<L::dfn[y.fi];});
	for (pii i:e1[p]) for (pii j:e1[p]) if (j!=i) e2[i.se].pb(j.se^1);
}
int dfn[M],cnn,co[M],ind[M],ml[M];
vector<int> vv[M];
void gel() {
	queue<int> q;
	for (int i=2;i<=m;i++) for (int j:e2[i]) ind[j]++;
	for (int i=2;i<=m;i++) if (!ind[i]) q.push(i);
	while (!q.empty()) {
		int p=q.front(); q.pop();
		dfn[++cnn]=p,co[p]=cnn;
		for (int i:e2[p]) if (!--ind[i]) q.push(i);
	}
	for (int ii=cnn;ii;ii--) { int i=dfn[ii];
		for (int j:e2[i]) ml[i]=max(ml[i],ml[j]+1);
		vv[ml[i]].pb(i);
	}
}
int rk[M]; ull kr[M];
void go() {
	for (int i:vv[0]) rk[i]=1;
	int now=vv[0].size();
	for (int d=1;vv[d].size();d++) {
		for (int i:vv[d]) {
			for (int &j:e2[i]) j=rk[j],kr[i]+=xox(j);
			sort(e2[i].begin(),e2[i].end(),greater<>());
		}
		sort(vv[d].begin(),vv[d].end(),[&](int x,int y){return e2[x]<e2[y];});
		ull lst=-1; int c=0;
		for (int i:vv[d]) {
			now++;
			if (kr[i]!=lst) c=now;
			rk[i]=c,lst=kr[i];
		}
	}
}
int st[N],tp;
void dfs1(int p,int f) {
	for (pii i:e1[p]) if (i.fi!=f) {
		st[++tp]=rk[i.se^1];
		dfs1(i.fi,p);
	}
}
void mian() {
	scanf("%d%d",&type,&n),m=(n-1)<<1|1;
	for (int i=1,x,y;i<n;i++) scanf("%d%d",&x,&y),e[x].pb(y),e[y].pb(x),e1[x].pb({y,i<<1}),e1[y].pb({x,i<<1|1});
	L::mian();
	scanf("%d",&q);
	if (type<=1) return solve1::mian();
	if (type<=2) return solve2::mian();
	dfs(1,0),gel(),go();
//	for (int i=2;i<=m;i++) printf("%d ",rk[i]); printf("\n");
//	for (int i=1;i<=n;i++) printf("  %d %d\n",fb[i].fi,fb[i].se);
	for (int o=1,s,t,ox,oy,r;o<=q;o++) {
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
//		cerr<<s<<" "<<t<<" "<<ox<<" "<<oy<<" "<<r<<"\n";
		if (s==t) { cout<<"1\n"; continue; }
		if (ox==0&&oy==0) {
			if (r==1) { cout<<"0\n"; continue; }
			tp=0,dfs1(s,0);
			sort(st+1,st+tp+1,greater<>());
			int w;
			if (L::dfn[t]<=L::dfn[s]&&L::dfn[s]<=L::dfm[t]) {
//				cerr<<"114514\n";
				auto it=lower_bound(e3[t].begin(),e3[t].end(),pii{s,I},
				[&](pii x,pii y){
					int cx=L::dfn[x.fi],cy=L::dfn[y.fi];
					return cx!=cy?cx<cy:x.se<y.se;
				});
//				assert(it-e3[t].begin()>0);
				w=((--it)->se);
//				assert(L::dfn[it->fi]<=L::dfn[s]);
			}
			else w=fb[t].se;
//			printf("   %d %d %d\n",w,rk[w],st[r]);
			cout<<(rk[w]>=st[r-1])<<"\n";
		}
		else cout<<"0\n";
	}
}
bool ORY; int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	int t; for (scanf("%d",&t);t--;)
	mian();
	cerr<<"\n"<<abs(&MEM-&ORY)/1048576<<"MB";
	return 0;
}
/*
这是啥
每个点会把儿子传上来的东西打包成一个大集合然后上传
然后每个点的包裹可以进行比较，就是把里面的东西拿出来从大到小排序然后比较 
感觉这个比较关系非常鬼畜啊？？有点对标最长待机了这个玩意。
然后看一眼问的是啥。
一种问法是判断 y 在 x 作根时的排名是否 <=r
还有一种是求一条链上有多少个 f(x,y)<=r
看看模拟有多少分。
#5,6 ok 8
#7,8 
首先如果两个集合的深度不同的话大小关系是直接确定的。只有深度相同的情况才有比较意义。
然后这个集合状物其实描述的就是子树形态。
强烈怀疑直接精细实现这个比较就 O(n^2*不知道什么东西) 过了。ok 8 
#1 菊花
简单讨论一下。ok 4
#2 r=1
只有 s=t 为 1。ok 4 
#3~4 r=2
只有 s 和其邻点可能为 1。
#9~11
有没有高效实现？
数据仍然随机，是不是什么赌同层点数不多然后瞎搞。或者是把小层数特判了。 

本质不同的子树只有 2n-2 棵而且很多层数极低
要不直接提前给它们排个序
具体来说是按深度从小到大处理所有子树
同深度就是按儿子子树的序列的字典序排序
随机数据下好像可以做到一个非常快的速度 
但是因为和度数有关所以不随机就容易倒闭
现在询问咋办
O(nm) 是容易的。考虑加速。
#3~4：dfs 的时候顺便维护一下次大值
考虑 dsu on tree 状物。

或者说可以，每条边向子树内贡献一个东西，向子树外贡献另一个东西
单点查询的话就是要维护一个点的第 r 大
看起来可以主席树上二分实现 #9~11 ok 12
#12~14 对每个根要询问一条根往下的链的所有信息
那么肯定是链上一个前缀在 r 内。尝试二分这条链？ok 12
#3~4 ok
#15~17 查询一个点在链上哪些根下排名 <=r
或者说链上哪些点的第 r 大不超过某个值 
这个有单调性吗？
 
#18,19 随机，但是是链询问
链长好像最多 O(sqrt)（ 

#2 哦怎么还有同构的问题？？ 
*/
