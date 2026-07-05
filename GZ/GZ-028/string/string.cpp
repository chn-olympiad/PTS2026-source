#include <bits/stdc++.h>

using namespace std;

#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define siz(x) (int)x.size()
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define all(x) x.begin(),x.end()
#define fil(a,x) memset(a,x,sizeof(a))
#define ppcnt(x) __builtin_popcount(x)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
我意思是，你维护 f[i][j][k][st]=0/1
表示当前匹配到 i 后缀，这个后缀已经预定了 j 的 lcp，之前贡献了 k 的答案，状态是 st 是否可行
st 有：
1. 关于 i+j 位置，是否强制为 0/1，或者没有限制 x
2. 是否出现过相等的情况 y
其实一共是 2*3-1 种，因为没有限制当且仅当你和 s 完全匹配了，此时意味着 (2)=1
那其实，先不慌，先写个暴力，卡常再说

好像，转移也有点爆，那拆步转移
那这样的话，st 里面，或者没有限制就也有可能是因为还在拆步
可以的

我们还需要倒过来 DP，好麻烦啊

具体而言，我们维护一个自动机 (i,j)，并基于此在 T 上运行
(i,j)->(i,j+1), when x=0, j<n，这意味着我继续往后延伸 lcp
(i,j,x)->(i+j-ne[j],ne[j],0/1/2)，这意味着我断掉了这个 lcp，
此时：在 1~j-ne[j] 这一段的东西，对应的 lcp 确定了，且 lcp+1 确定，对于一个位置 p，可能贡献常数，也可能贡献 i-p
因此，我们在自动机上倒着做，那么一段转移的 i-p 实际上是确定的。
自动机上，每个状态有之多 2c 条出边，因此入边总数是对的。
基于此的 bitset 优化，也就只能运行在 k 上了。

// 另一方面的思考是，对于同样的 (j,k,st)，我只要最小的 i，这意味着我们 dp 直接压掉了一个 n
注意到不同的 i 对之后的贡献是不一样的，但是确实不需要所有 i

以上推理，有一定道理，契合 2G 空间
还有一个问题是，需要记录方案，实际上倒过来做可能总是可以的

哦其实我的意思是，这样的话记忆化搜索也是可行的
*/

typedef long long LL;
typedef pair<int,int> PII;
typedef unsigned long long ull;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=203,M=3003;

bool ST;

int n,m; char ch[N];
int ne[N];
int a[N],s[N],ci[N],s2[N],ci2[N];
bitset<M> f[M][N][7];
struct opt{int dt,j,x,di,dk,op;}; vector<opt> G[N][7],D[N][7];

// (i,j,k,x,y) -> (i-dt,j2,k+di*i+dk,x2,y2);
// (i+dt,j2,k-di*i-(di*dt+dk),x2,y2) -> (i,j,k,x,y);
int id(int x,int y) {return (x==3)?6:x*2+y;}
void adde(int j,int x,int y,int dt,int j2,int x2,int y2,int di,int dk,int op) {
	G[j][id(x,y)].pb((opt){dt,j2,id(x2,y2),di,dk,op});
	D[j2][id(x2,y2)].pb((opt){dt,j,id(x,y),di,di*dt+dk,op});
}
string ans;
void dfs(int i,int j,int x,int k) {
	if(!i) return ;
	for(opt t:G[j][x]) if(f[i-t.dt][t.j][t.x][k+t.di*i+t.dk]) {
		if(t.op<=1) ans+=to_string(t.op);
		return dfs(i-t.dt,t.j,t.x,k+t.di*i+t.dk);
	}
}
void solve()
{
	fil(s,0),fil(ci,0),fil(s2,0),fil(ci2,0),fil(ne,0);
	cin>>n>>m>>(ch+1); a[n+1]=-1;
	rep(i,1,n) a[i]=ch[i]-'0';
	ne[1]=0;
	for(int i=2,j=0;i<=n;i++) {
		while(j && a[i]!=a[j+1]) j=ne[j];
		if(a[i]==a[j+1]) ++j;
		ne[i]=j;
	}
	if(a[1]==1) ci[0]++;
	rep(i,1,n) {
		int c=(i==n?0:!a[i+1]);
		rep(j,1,i-ne[i]) {
			int lcp=0;
			while(j+lcp<=i && a[j+lcp]==a[1+lcp]) ++lcp;
			if(j==1) {
				if(i<n) {
					if(c<a[1+lcp]) ci[i]++,s[i]-=(j-1);
					else s[i]+=lcp;
					s2[i]+=i;
				} else s[i]+=i-1,s2[i]+=i-1;
			} else {
				if(a[j+lcp]<a[1+lcp]) ci[i]++,s[i]-=(j-1),ci2[i]++,s2[i]-=(j-1);
				else s[i]+=lcp,s2[i]+=lcp;
			}
		}
		// cerr<<i<<' '<<s[i]<<' '<<ci[i]<<"\n";
	}
	// nxt=x, x=2->nxt=01, x=3->nxt=empty, y=0/1 
	// ans=f[0][0][m][3][1], begin=f[len][0][0][2][0];
	rep(j,0,n) rep(x,0,3) rep(y,0,1) if(x!=3 || y!=0) {
		vector<opt>().swap(G[j][id(x,y)]);
		vector<opt>().swap(D[j][id(x,y)]);
	}
	rep(j,0,n) rep(x,0,3) rep(y,0,1) {
		if(x==3 && y==0) continue ;
		if(x<=1) {
			if(j<n && a[j+1]==x)  adde(j,x,y,0,j+1,2,y,0,0,x); // 往后扩展匹配
			if(j==0 && a[j+1]!=x) adde(j,x,y,1,0,2,y,ci[j],s[j],x); // 如果匹配数为 0，我至少得先让他往后移动 1，才能允许匹配倒闭
			if(0<j && j<n && a[j+1]!=x) adde(j,x,y,j-ne[j],ne[j],x,y,ci[j],s[j],2); // 匹配倒闭，计算贡献
			if(j==n) 			 adde(j,x,y,j-ne[j],ne[j],x,1,ci[j],s[j],2); // 匹配不得不倒闭，计算贡献，并记录已经存在子串
		} else if(x==2) {
			if(y|(j==n)) adde(j,x,y,0,j,3,1,0,0,2); // 既然 i+j 不被钦定，我就可以钦定他无法扩展了
			adde(j,x,y,0,j,0,y,0,0,2); // 我可以直接钦定下一个是啥，因为注意到 01->2 的时候，j 总是会前进
			adde(j,x,y,0,j,1,y,0,0,2);
			// if(j<n)  adde(j,x,y,0,j+1,2,y,0,0); // 扩展匹配
			// adde(j,x,y,j-ne[j],ne[j],!a[j+1],y|(j==n),ci[j],s[j]);// 钦定匹配倒闭
			// if(j==n) adde(j,x,y,j-ne[j],ne[j],2,1,ci[j],s[j]); // 断掉匹配
		} else { // 不再扩展了
			if(j) adde(j,x,y,j-ne[j],ne[j],x,y,ci2[j],s2[j],2);
		}
		// if(j<n && x==2) adde(j,x,y,0,j+1,2,y,0); // G[j][x][y].pb((opt){0,j+1,2,y,0});
		// if(j<n && x==2) adde(j,x,y,j-ne[j],ne[j],!a[j+1],y,2);
	}
	rep(i,0,M-1) rep(j,0,min(i,n)) rep(x,0,6) f[i][j][x].reset();
	f[0][0][id(3,1)][m]=1;
	rep(i,0,M-1) {
		per(j,min(i,n),0) for(int x:{0,1,3,2}) rep(y,0,1) if(x!=3 || y!=0) {
			for(opt t:D[j][id(x,y)]) if(i+t.dt<M && t.di*i+t.dk>=0) 
				f[i+t.dt][t.j][t.x]|=f[i][j][id(x,y)]>>(t.di*i+t.dk);
		}
		if(f[i][0][id(2,0)][0]) {
			ans="";
			dfs(i,0,id(2,0),0);
			cout<<ans<<"\n";
			// if(siz(ans)>m) cerr<<n<<' '<<m<<' '<<siz(ans)<<' '<<(ch+1)<<"\n";
			return ;
		}
	}
	cout<<"Impossible\n";
}

bool ED;
int main()
{
	ios::sync_with_stdio(0),cin.tie(0);
	// freopen("string7.in","r",stdin);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	int sid,T; cin>>sid>>T;
	while(T--) solve();

	cerr<<(&ST-&ED)*1.0/1024/1024<<"MB\n";
	cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
	return 0;
}
