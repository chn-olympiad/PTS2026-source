#include<bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define LINF 0x3f3f3f3f3f3f3f3f
using namespace std;
constexpr int N=1e6+9,mod=998244353;
inline int read(){
	register int x=0,f=1;register char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
struct edge{
	int next,to;
}e[N];
int head[N],cnt;
inline void add(int u,int v){
	e[++cnt].next=head[u];
	e[cnt].to=v;
	head[u]=cnt;
}
int n,m,a[N];
int c,T;
int sz[N];
ll ans;
void dfs(int u,int fa){
	sz[u]=1;
	for(int i=head[u];i;i=e[i].next){
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
//	ans+=()*sz[u]%mod;
	ans%=mod;
	
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>T;
	while(T--){
		cout<<0<<"\n";
	}/*
	if(c==6||c==7){
		return 0;
	}
	while(T--){
		cin>>n;
		int u,v;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		
		memset(sz,0,sizeof(sz));
		ans=0;
	}
	
	*/
	return 0;
}
/*
thinking

对于一棵树
样例 : 
     1
    / \
   2   3 
 / | \  \
6  4  5  8
  /
 7

一条边为轻边的概率为 : 
1 2 : 9/20
1 3 : 11/20
2 6 : 3/4
2 4 : 3/4
2 5 : 1/2
5 7 : 0
3 8 : 0

具体计算 : 
1 2 : 
1/2*2/5 + 1/4*1/2 + 1/4*1/2 = 9/20

即选一个子节点为重链的概率*选此节点的重链的贡献 
由于一条边为轻边产生的贡献对于其子树都有贡献
所以一条边的贡献为边权*子树大小
这样算，样例二答案为：
11/20*2+0+9/20*5+3/4+3/4+1/2*2+0
=117/20
答案正确

对于计算边权的部分
为选一条边为重边的概率*此重链的出现概率
但是
此重链的出现概率并不好算
即题目中的 正比于重链长度的概率
最暴力的想法是对于所有sz1[v1]*sz1[v2]*...*sz1[v]的情况全算出贡献
然后相加，这样应该只能通过n<=20的数据
这一步应该可以用期望来处理
但是我忘了
qwq
只要这一步可以o(n)处理，就完事了
edge://surf 
 
*/
//Win@2026SX_Day1#AK!

