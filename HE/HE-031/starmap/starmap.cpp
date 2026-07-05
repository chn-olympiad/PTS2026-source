#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define lowbit(x) (x & (- x))
const int _ = 666;
int K, nn, mm, x[_], y[_], pp, b[_], ans, aa;
bool g[_][_];
vector<int> zhuang, rr;
void init(int c, int t){
	return ;
}
inline void gai(int z){
	int tot = 0;
	for(int i = 1; i <= nn; i ++){
		if((1 << (i - 1)) & z){
			b[++ tot] = i;
		}
	}
	for(int i = 1; i <= tot; i ++){
		for(int j = i + 1; j <= tot; j ++){
			aa += ((g[b[i]][b[j]] == 0) ? 1 : - 1);
			g[b[i]][b[j]] ^= 1;
			g[b[j]][b[i]] = g[b[i]][b[j]];
		}
	}
	return ;
}
int ci;
inline void baoli(int nw){ci++;
	if(aa > ans){
		ans = aa;
		rr = zhuang;
	}
	if(ans == nn * (nn - 1) / 2 || ci > 1e6){
		return ;
	}
	if(nw > pp){
		return ;
	}
	for(int i = 1; i <= (1 << nn) - 1; i ++){
		if(__builtin_popcount(i) == K){
			gai(i);
			zhuang. push_back(i);
			baoli(nw + 1);
			gai(i);
			zhuang. pop_back();
		}
	}
	return ;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	ci = 0;
	nn = n, mm = m;
	K = k;
	memset(g, ans = 0, sizeof(g));
	for(int i = 0; i < u. size(); i ++){
		x[i + 1] = u[i];
	}
	for(int i = 0; i < v. size(); i ++){
		y[i + 1] = v[i];
	}
	for(int i = 1; i <= m; i ++){
		g[x[i]][y[i]] = g[y[i]][x[i]] = 1;
		ans ++;
	}
	aa = ans;
	if(n <= 8){
		pp = min(p, 10);
		baoli(1);
		report(ans);
		vector<int> cun;
		for(int i = 0; i < rr. size(); i ++){
			int h = rr[i];
			cun. clear();
			for(; h; h -= lowbit(h)){
				int g = lowbit(h);
				cun. push_back(__lg(g) + 1);
			}
			invert(cun);
		}
	}
	else{
		report(n * (n - 1) / 2);
	}
}
//欸您猜怎么着我昨天晚上梦见T3是交互结果梦是反的。
//呵…梦是反的………
//梦是反的啊！（超大声。
//气笑了。
//先别笑，我Day-1的时候梦见我Day2爆蛋了。
