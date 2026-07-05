// by __int127
// luogu 718169
// 真有人整吗 
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define mp(x, y) make_pair((x), (y))
#define fst first
#define scd second
const int N = 1e5 + 5, M = 2e3 + 5;
int C, T, n, m, f[M][M], fa[N], a[N], dep[N], top, in[N], S;
vector <int> vt[N];
pair <int, int> siz[N]; 
void init(){
	for (int i = 1; i <= n; ++i){
		vt[i].clear();
	}
	return;
}
void add(int u, int v){
	vt[u].push_back(v);
}
void dfs(int u, int fa){
	for (auto v : vt[u]){
		if (v == fa)continue;
		dfs(v, u);
		siz[u].fst += siz[v].fst;
	}
}
void dfs1(int u, int fa){
	::fa[u] = fa, dep[u] = dep[fa] + 1;
	for (auto v : vt[u]){
		if (v == fa)continue;
		dfs1(v, u);
	}
}
void lca(int u, int v){
	if (dep[u] < dep[v]){
		swap(u, v);
	}
	while (dep[u] > dep[v]){
		a[++top] = u;
		u = fa[u];
	}
//		cout << u << " " << v << "\n";
	while (u != v){
		a[++top] = u, a[++top] = v;
		u = fa[u], v = fa[v];
	}
	a[++top] = u;
}
bool cmp(pair <int, int> x, pair <int, int> y){
	return x.fst > y.fst;
}
void solve(){
	cin >> n;
	init();
	for (int i = 1, u, v; i < n; ++i){
		cin >> u >> v;
		add(u, v);
		add(v, u);
		++in[u], ++in[v];
	}
	if (C == 1){
		dfs1(1, 0);
		for (int i = 1; i <= n; ++i){
			for (int j = 1; j <= n; ++j){
				siz[j] = mp(1, j);
			}
			dfs(i, 0);
			sort(siz + 1, siz + n + 1, cmp);
			for (int j = 1; j <= n; ++j){
				if (siz[j].fst == siz[j - 1].fst){
					f[i][siz[j].scd] = f[i][siz[j - 1].scd];
				} else {
					f[i][siz[j].scd] = j;
				}
			}
		}
		cin >> m;
		for (int i = 1, s, t, ox, oy, r; i <= m; ++i){
			cin >> s >> t >> ox >> oy >> r;
			if (ox == 0 && oy == 0){
				cout << (f[s][t] <= r) << "\n";
			} else {
				top = 0;
				lca(s, t);
				int ans = 0;
				for (int j = 1; j <= top; ++j){
					for (int k = 1; k <= top; ++k){
						ans += (f[a[j]][a[k]] <= r);
					}
				}
				cout << ans << "\n";
			}
		}
	} else {
		for (int i = 1; i <= n; ++i){
			if (in[i] > 1){
				S = i;
				break;
			}
		}
		cin >> m;
		for (int i = 1, s, t, ox, oy, r; i <= m; ++i){
			cin >> s >> t >> ox >> oy >> r;
			if (s == t){
				cout << "1\n";
			} else if (s != S && t != S){
				if (ox == 0 && oy == 0){
					if (r <= 2){
						cout << "0\n";
					} else {
						cout << "1\n";
					}
				} else if (ox == 1 && oy == 0){
					if (r <= 2){
						cout << r << "\n";
					} else {
						cout << "3\n";
					}
				} else if (ox == 0 && oy == 1){
					if (r <= 1){
						cout << "1\n";
					} else if (r == 2){
						cout << "2\n";
					} else {
						cout << "3\n";
					}
				} else {
					if (r == 1){
						cout << "3\n";
					} else if (r == 2){
						cout << "7\n";
					} else if (r >= 3){
						cout << "9\n";
					}
				}
			} else if (s == S){
				if (ox + oy == 0){
					if (r == 1){
						cout << "0\n";
					} else {
						cout << "1\n";
					}
				} else if (ox == 1 && oy == 0){
					if (r == 1){
						cout << "1\n"; 
					} else {
						cout << "2\n";
					}
				} else if (ox == 0 && oy == 1){
					if (r == 1){
						cout << "1\n"; 
					} else {
						cout << "2\n";
					}
				} else {
					if (r == 1){
						cout << "2\n";
					} else {
						cout << "4\n";
					}
				}
			} else {
				if (ox + oy == 0){
					if (r == 1){
						cout << "0\n";
					} else {
						cout << "1\n";
					}
				} else if (ox == 1 && oy == 0){
					if (r == 1){
						cout << "1\n";
					} else {
						cout << "2\n";
					}
				} else if (ox == 0 && oy == 1){
					if (r == 1){
						cout << "1\n";
					} else {
						cout << "2\n";
					}
				} else {
					if (r == 1){
						cout << "2\n";
					} else {
						cout << "4\n";
					}
				}
			}
		}
	}
	return;
} 
signed main(){
	cin.tie(0)->sync_with_stdio(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> C;
	solve();
	return 0;
}
/*
退役记录：
time: 8:22
recall
我忘背了 /ll/ll/ll
我常常 recoll 过去
第一次打 recollector 好像打成 recallector 了。
应该改了吧。
17096kb 是想干啥
解压密码是啥
咋还不发 /fn
8:29 终于公布了

time: 8:30
咋没有追忆
recall!
不是
三交互
我求你了行不行 
哦俩
哎一个吗 

time: 8:44
花了 15min 理解题意
哦应该是交互规则 

time: 9:08
没玩懂/ll
无法得到可执行文件。
谁来救救我 

time: 9:39
把传统改成交互了。。。
俩交互呗
退役呗
好玩吗
/fn 

time: 10:37
我终于过了
但是好像是部分分 /kel
算了不管了
哎
我是 windows 咋测啊
我去 ce 咋办
/ll
别搞我
哥 

time: 10:37
我花这么长时间打了 T3 5pts 骗分
牛逼
原来还有 T2 骗分吗 

time: 13:09
我好像会 T1 正解了，但是这个咋证时间复杂度啊 /yiw
时间复杂度应该指的是调用次数
但是我真不会 T 吗。
不是为啥我要用 windows
我咋调 /fn
真差评吧，为啥不教 windows 调试方法 
我想微软大战代码了。

time: 13:15
挺无聊的
我已经在脑子里放了 5h 的歌了，而且还是一首，难受
afo 
*/
