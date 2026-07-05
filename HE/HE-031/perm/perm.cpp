#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int _ = 110;
int g[_][_], m, p[_], rin[30010], b[30010], hhhhh;
bool ans, v[30010], cnt[_];
void init(int c, int t){
	hhhhh = c;
	return ;
}
vector<int> a, as;
inline void suan(){
	for(int kuai = 1; kuai <= m; kuai ++){
		for(int i = 0; i < m - kuai + 1; i ++){
			int j = i + kuai - 1;
			cnt[0] = cnt[1] = cnt[2] = cnt[3] = cnt[4] = cnt[5] = cnt[6] = cnt[7] = cnt[8] = cnt[9] = cnt[10] = 0;
			for(int k = i; k <= j; k ++){
				cnt[a[k]] = 1;
			}
			int k = 0;
			for(k = 0; k < m; k ++){
				if(! cnt[k]){
					break;
				}
			}
			if(k != g[i][j]){
				return ;
			}
		}
	}
	ans = 1;
	as. clear();
	for(int i = 0; i < m; i ++){
		as. push_back(a[i]);
	}
	return ;
}
inline void baoli(int nw){
	if(ans){
		return ;
	}
	if(nw > m - 2){
		suan();
		return ;
	}
	for(int i = 0; i < m; i ++){
		if(! v[i]){
			a[nw] = i;
			v[i] = 1;
			baoli(nw + 1);
			a[nw] = 0;
			v[i] = 0;
		}
	}
	return ;
}
std::vector<int> perm(int n){
	memset(v, 0, sizeof(v));
	m = n;
	ans = 0;
	a. clear();
	for(int i = 0; i < n; i ++){
		a. push_back(0);
	}
if(n <= 10){
	for(int i = 0; i < n; i ++){
		for(int j = i; j < n; j ++){
			g[i][j] = query(i, j);
		}
	}
	a[n - 1] = g[0][n - 2], a[0] = g[1][n - 1];
	v[a[0]] = v[a[n - 1]] = 1;
	baoli(1);
	for(int i = 0; i < n; i ++){
		a[i] = as[i];
	}
}
else if(query(0, 0) == 1){
	for(int i = 1; i < n; i ++){
		rin[i] = query(0, i);
		b[i] = rin[i];
	}
	int tot = unique(b + 1, b + n) - b - 1;
	for(int i = 1; i <= tot; i ++){
		v[b[i]] = 1;
	}
	rin[0] = 1;
	int na = 1, nb = 1;
	for(int i = 1; i < n; i ++){
		if(rin[i] == rin[i - 1]){
			while(v[na]){
				na ++;
			}
			a[i] = na;
			na ++;
		}
		else{
			a[i] = b[nb ++];
		}
	}
}
else if(hhhhh >= 11 && hhhhh <= 12){
	memset(v, 0, sizeof(v));
	int p = - 1;
	for(int i = 0; i < n; i ++){
		rin[i] = query(0, i);
		if(rin[i] && p == - 1){
			p = i;
		}
		v[rin[i]] = 1;
	}
	int na = n - 1, nb = p;
	for(int i = 0; i < n; i ++){
		if(i < p){
			while(na && v[na]){
				na --;
			}
			a[i] = na;
			na --;
		}
		if(i == p){
			a[i] = 0;
			continue;
		}
		if(i > p){
			a[i] = rin[nb ++];
		}
	}
}
	return a;
}

/*
哎呀怎么今年省选考交互？？！
我从来没写过交互题欸………
其实我什么东西都不会用。。。
输了………
*/
//考完就跳海(bushi。
//模拟赛我看到交互都直接跳的，结果直接回旋镖了wuwuwu………
///*
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
//怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊怎么办啊
///*
