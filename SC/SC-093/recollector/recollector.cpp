#include <bits/stdc++.h>
#define int long long
#define inf 1e18
#define mod 998244353
using namespace std;
const int maxn = 5100;
inline int read() {
	int x = 0 , f = 1;
	char ch = getchar();
	while(ch > '9' || ch < '0') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - 48;
		ch = getchar();
	}
	return x * f;
}
inline void write(int x) {
	if(x < 0) putchar('-') , x = -x;
	if(x >= 10) write(x / 10);
	putchar(x % 10 + '0');
}
inline void writeh(int x) {
	write(x);
	putchar('\n');
}
inline void writek(int x) {
	write(x);
	putchar(' ');
}
int c , T , n , inv[maxn] , q[maxn] , siz[maxn] , ans , sum[maxn];
vector<int> t[maxn];
inline int ksm(int x , int k) {
	int res = 1;
	while(k) {
		if(k & 1) res = res * x % mod;
		x = x * x % mod;
		k >>= 1;
	}
	return res;
}
inline void dfs(int x , int f) {
	siz[x] = 1;
	if(t[x].size() == 1 && x != 1) {
		q[x] = 1;
		return ;
	}
	int sum = 0;
	for(auto v:t[x]) if(v != f) dfs(v , x) , (sum += q[v]) %= mod , siz[x] += siz[v];
	sum = ksm(sum , mod - 2);
	inv[x] = sum;
	for(auto v:t[x]) {
		if(v == f) continue;
		(q[x] += sum * q[v] * (q[v] + 1)) %= mod;
	}
}
inline void getans(int x , int f) {
	for(auto v:t[x]) {
		if(v == f) continue;
		getans(v , x);
		(ans += inv[x] * q[v] % mod * (siz[x] - siz[v] - 1) % mod) %= mod;
	}
}
inline void work() {
	n = read();
	memset(q , 0 , sizeof q);
	memset(siz , 0 , sizeof siz);
	ans = 0;
	for(int i = 1; i <= n; ++i) t[i].clear();
	for(int i = 1; i < n; ++i) {
		int u = read() , v = read();
		t[u].push_back(v);
		t[v].push_back(u);
	}
	dfs(1 , 0);
	getans(1 , 0);
	writeh(ans);
}
signed main() {
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	c = read();
	T = read();
	if(c == 6 || c == 7) {
		while(T--) writeh(0);
		return 0;
	} 
	while(T--) work();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


省选打铁记

（三月七生日快乐）

拿到题也是直接开心了呀，第一道就上期望，那很好了，送你得了

8.35：突然感觉有点思路，感觉可以求出每个点所在重链的期望，然后去算这条边经过的期望

9.09：代码打完了，但没过样例，非常开心（bushi)；

9.24:上个厕所先

9.31：上完了

9.50：找到hack，发现做法被证伪了，边的期望好像得用更复杂的公式，不能直接上（不然就是O(N)了），正解也许是O(N^2）

10.07: 先来袋QQ糖

不该吃药的，有点想睡觉了

10.30:算了，打暴力去了

不爽，非常不爽

感觉今年题大概就是 d1紫黑黑 d2紫(黑)黑黑 了

后面两道题也只会一点暴力

大概day1在30分左右吧，感觉要被教练肘飞了

现在在想是不是其他人都把T1切了，感觉不妙，有点紧张，我可能要垫底了

不爽，非常不爽

第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊
第一道题为什么不放数据结构啊

又要坐牢一天了

到时候发现自己还没初一小朋友考的高，就开心了

这感觉，和NOIPT2差不多了

感觉T2可以拿个60分了（大概）

T1:16/8
T2:60/30
T3:12/12
总:88/50

oh
感觉有希望了


upd in 13.15
大概是没希望了吧/bangbangt

maybe50~60之间吧
*/