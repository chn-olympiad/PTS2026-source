#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline ll read(){
	ll res = 0, flg = 1;
	char c = getchar();
	for(; c > '9' || c < '0'; c = getchar()) if(c == '-') flg = -flg;
	for(; c >= '0' && c <= '9'; c = getchar()) res = res * 10 + (c - '0');
	return res * flg;
}
#define rep(i, l, r) for(int i = l; i <= r; i++)
#define per(i, l, r) for(int i = l; i >= r; i--)
#define fpf(...) fprintf(stderr, __VA_ARGS__)

#define FILE_NAME "recollector"
int Test_case_id, Test_case_num;

const int N = 5005;
const ll mod = 998244353;

int n;

//void debug_frac(ll tmp){
//	rep(i, 1, 10000){
//		if(tmp * i % mod < 10000){
//			fpf("frac: %d / %d\n", tmp * i % mod, i);
//			return;
//		}
//	}
//}

ll qpow(ll a, ll b){
	ll res = 1;
	while(b){
		if(b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
ll inv(ll a){
	return qpow(a, mod - 2);
}

ll ans;

vector<int> tr[N];

struct Info{
	ll p;
	int l;
};
vector<Info> info[N];

struct Info2{
	ll p;
	ll sum_l;
	vector<pair<int, int>> vec; 
};

int siz[N];

//void dfs2(int u, int fa){
//	fpf("u: %d, fa: %d\n", u, fa);
//	for(int v : tr[u]){
//		if(v == fa) continue;
//		dfs2(v, u);
//	}
//}

void dfs(int u, int fa){
//	fpf("u: %d, fa: %d\n", u, fa);
	
	siz[u] = 1;
	
	int son_cnt = 0;
	for(int v : tr[u]){
		if(v == fa) continue;
		dfs(v, u);
		son_cnt++;
		siz[u] += siz[v];
	}
	if(son_cnt == 0){
		info[u].push_back({1, 1});
		return;
	}
	vector<Info2> tmp, tmp2;
	
	tmp.push_back({1, 0, vector<pair<int, int>>()});
	
	for(int v : tr[u]){
		if(v == fa) continue;
		
		tmp2.clear();
		for(Info2 pre : tmp){
			for(Info cur : info[v]){
				Info2 nxt = pre;
				nxt.vec.push_back(make_pair(v, cur.l));
				nxt.sum_l += cur.l;
				nxt.p = nxt.p * cur.p % mod;
				tmp2.push_back(nxt);
			}
		}
		tmp.swap(tmp2);
	}
	
//	fpf("debuging tmp of u, u: %d\n", u);
//	fpf("============================================================================================================\n");
//	for(Info2 cur : tmp){
//		fpf("\n==============================\n");
//		fpf("p: %lld\n", cur.p); debug_frac(cur.p);
//		fpf("sum_l: %lld\n", cur.sum_l);
//		fpf("vec: ");
//		for(pair<int, int> pii : cur.vec){
//			fpf("(%d, %d), ", pii.first, pii.second);
//		}
//		fpf("\n==============================\n");
//	}
	
	for(Info2 cur : tmp){
		for(pair<int, int> pii : cur.vec){
			int v = pii.first, l = pii.second;
			ll choose_p = l * inv(cur.sum_l) % mod;
			ans = (ans + cur.p * choose_p % mod * (siz[u] - siz[v] - 1) % mod) % mod;
			info[u].push_back({cur.p * choose_p % mod, l + 1});
		}
	}
//	fpf("============================================================================================================\n");
//	
//	
//	fpf("debuging info[u], u: %d\n", u);
//	fpf("============================================================================================================\n");
//	for(Info test : info[u]){
//		fpf("p: %lld, l: %d\n", test.p, test.l);
//		debug_frac(test.p);
//	}
//	fpf("============================================================================================================\n");
}

/*
0 1
5
1 2
1 3
2 4
2 5

---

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

---

0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/

void solve_test_case(){
	n = read();
	
	rep(i, 1, n - 1){
		int u = read(), v = read();
		tr[u].push_back(v);
		tr[v].push_back(u);
	}
	
//	dfs2(1, 0);
	
	dfs(1, 0);
	
	cout << ans << '\n';
//	debug_frac(ans);
	
	rep(u, 1, n){
		tr[u].clear();
		info[u].clear();
		siz[u] = 0;
//		res[u] = el[u] = 0;
	}
	ans = 0;
}
signed main(){
//	debug_frac(665496238);
//	debug_frac(549034400);
	
	#ifndef LOCAL_TEST
		#ifdef FILE_NAME
			freopen(FILE_NAME ".in", "r", stdin);
			freopen(FILE_NAME ".out", "w", stdout);
		#endif
	#endif
	
	#ifdef LOCAL_TEST
//		freopen("recollector4.in", "r", stdin);
//		freopen("mine.out", "w", stdout);
	#endif
	Test_case_id = read(), Test_case_num = read();
	while(Test_case_num--){
		solve_test_case();
	}
	return 0;
}
