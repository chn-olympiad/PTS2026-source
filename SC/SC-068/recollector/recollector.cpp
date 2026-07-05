#include<bits/stdc++.h>
#define ll long long
using namespace std;

bool begin_mem;

const int MAXN = 5e3+5;//
const ll Mod = 998244353;
int n, sz[MAXN], vst[MAXN];
ll ans, inv[MAXN], f[MAXN][MAXN], f0[MAXN], g[MAXN], h[MAXN][MAXN];
vector<int> edge[MAXN];

inline ll Quick_Power(ll x, ll p){
	if(!p)	return 1;
	ll tmp = Quick_Power(x, p>>1);
	if(p&1)	return tmp*tmp%Mod*x%Mod;
	return tmp*tmp%Mod;
}

inline void DP(int x){
	vst[x] = 1, sz[x] = 0, f[x][0] = 1;
	for(int to : edge[x]){
		if(vst[to])	continue;
		DP(to);
		for(int i = 0; i <= sz[x]+sz[to]; i++)
			g[i] = f[x][i], f[x][i] = 0;
		for(int i = 0; i <= sz[x]; i++)
			for(int j = 0; j <= sz[to]; j++)
				(f[x][i+j] += g[i]*h[to][j]) %= Mod;
		sz[x] += sz[to];
	}
	++sz[x];
	f[x][sz[x]] = 0;
	for(int i = 0; i <= sz[x]; i++)	h[x][i] = 0;
	for(int to : edge[x]){
		if(vst[to])	continue;
		int lim = sz[to];
		while(lim and !h[to][lim])	--lim;
		assert(lim);
		ll qwq = Quick_Power(h[to][lim], Mod-2), sum = 0;
		for(int i = 0; i <= sz[x]; i++)	f0[i] = f[x][i];
		for(int i = sz[x]-sz[to]; i >= 0; i--){
			g[i] = qwq*f0[i+lim]%Mod;
			for(int j = 0; j <= lim; j++){
				(f0[i+j] += Mod-h[to][j]*g[i]%Mod) %= Mod;
				ll p = g[i]*h[to][j]%Mod*j%Mod*inv[i+j];
				(h[x][j+1] += p) %= Mod;
				(sum += p) %= Mod;
			}
		}
		(ans += (1+Mod-sum)*sz[to]) %= Mod;
	}
	if(edge[x].size() == 1) h[x][1] = 1;
	vst[x] = 0;
	return;
}

bool end_mem;

int main(){
	cerr<<abs((&end_mem)-(&begin_mem))/1024/1024<<endl;
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int id, t; scanf("%d%d", &id, &t);
	while(t--){
		scanf("%d", &n);
		ans = 0;
		for(int i = 1; i <= n; i++){
			edge[i].clear();
			inv[i] = Quick_Power(i, Mod-2);
		}
		for(int i = 1; i < n; i++){
			int u, v; scanf("%d%d", &u, &v);
			edge[u].push_back(v), edge[v].push_back(u);
		}
		DP(1);
		printf("%lld\n", ans);
	}
	
	return 0;
}
/*
我常常追忆过去，中间忘了，我该在哪里停留我问我自己

喵喵喵闺蜜要不要和我玩第五人格

男人至死是少年，所以男同性恋和女异性恋都是正太控 

哈哈哈，喵喵喵，嘻嘻嘻，汪汪汪。

省选应该没人翻代码吧？

re- 大家族再添一员猛将 

这集神了
神在哪
神在原后面 

用毒蛇的毒毒毒蛇，毒蛇会不会被毒死
用蜜蜂的蜜蜜蜜蜂，蜜蜂会不会被蜜死
用奶牛的奶奶奶牛，奶牛会不会被牛死 

辛巴巴巴卢比拉
白菜对我笑 :D 白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  
白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D
白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  
白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  
白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  
白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  
白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  白菜对我笑 :D  

哈哈哈，怎么又是 counting 啊。

尝试对每一条边计算其为轻链的概率。

先计算一个每个点期望的重链长度。
这个能不能直接递推呢？？？
注意我们可以做 O(n^2)。

长度。总量。
高维 DP 可以做。但怎么优化？
感觉能直接做。
前后缀处理总量，再拼起来？
其实可以算整体，然后减去这棵子树本身？
时间复杂度？或许可行。
反正我都是娱乐选手，我直接写了。

O(n^3) 的，而且多项式求逆部分很麻烦。

或许有结论：每个点至多有 O(sqrt(n)) 种链长。错误。

还有一种基于子树大小的分治：
如果 < sqrt(n)，那么使用除法。
否则 > sqrt(n)，使用前后缀拼凑。
不行。

感觉可以这么做：
长链剖分，然后每次只对轻链操作
这样显然可以做到 O(n^2)，因为每条链只会执行一次 O(len*n) 的删除操作。
我草，这样为什么就可以了？我自己都很蒙啊。
实际上可以这么写：将链长最长的放到最后。 
那么现在的问题依旧是如何执行删除操作。
显然我们有其中一个函数的最高非零位，如此可以解决。

我是傻逼，这是个唐题。直接做删除操作复杂度就是对的。 
*/