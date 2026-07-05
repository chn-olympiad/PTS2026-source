#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
inline int read(){
	int t = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9'){if(ch == '-') f = -f; ch = getchar();}
	while(ch >= '0' && ch <= '9') {t = t * 10 + ch - '0'; ch = getchar();}
	return t * f;
}
//考虑 dpij 表示 i 这个子树，重链长为 j 的概率
//我们可以算出来 分母的期望，可以通过上下节背包来优化
//然后我们可以直接算
int n;
const int N = 5010, MOD = 998244353;
int quick_pow(int a, int b){
	if(!b) return 1;
	if(b & 1) {
		return a * quick_pow(a, b - 1) % MOD;
	}
	else{
		int tmp = quick_pow(a, b / 2);
		return tmp * tmp % MOD;
	}
}
vector<int>ne[N], e[N];
int mxl[N];
int siz[N];
void dfs_mxl(int now, int ff){
	siz[now] = 1;
	for(auto y: ne[now]){
		if(y == ff) continue;
		dfs_mxl(y, now);
		e[now].push_back(y);
		mxl[now] = max(mxl[now], mxl[y]);
		siz[now] += siz[y];
	}
	mxl[now] ++;
}
int inv[N];
int ans[N];
void add(int &x, int y){
	x += y; x -= (x >= MOD ? MOD : 0);
}
struct Data{
	vector<int> a;
	int siz;
	friend Data operator * (Data x, Data y){
		Data tmp;
		tmp.a.clear(); tmp.a.resize(x.a.size() + y.a.size() + 1);
		for(int i = 0; i < x.siz + y.siz; i++){
			tmp.a[i] = 0;
		}
		tmp.siz = x.siz + y.siz;
		if(x.siz > y.siz){
			for(int i = 0; i <= x.siz; i++){
				if(x.a[i] == 0) continue;
				for(int j = 0; j <= y.siz; j++){
					add(tmp.a[i + j], x.a[i] * y.a[j] % MOD);
				}
			}
		}
		else{
			for(int j = 0; j <= y.siz; j++){
				if(y.a[j] == 0) continue;
				for(int i = 0; i <= x.siz; i++){
					if(x.a[i] == 0) continue;
					add(tmp.a[i + j], x.a[i] * y.a[j] % MOD);
				}
			}
		}
		return tmp;
	}
};
Data tl[N], dp[N];

void dfs(int now, int ff){
	if(mxl[now] == 1){
		dp[now].a[0] = 0;
		dp[now].a[1] = 1;
		return ;
	}
	for(auto y: e[now]){
		dfs(y, now);
	}
	tl[0].siz = 0;
	tl[0].a.resize(1);
	tl[0].a[0] = 1;
	for(int i = 0; i < e[now].size(); i++){
		int y = e[now][i];
		tl[i + 1] = tl[i] * dp[y];
	}
	Data res;
	res.siz = 0;
	res.a.resize(1);
	res.a[0] = 1;
	for(int i = e[now].size() - 1; i >= 0; i--){
		int y = e[now][i];
		Data ok = tl[i] * res;
		for(int k = 0; k <= ok.siz; k++){
			if(!ok.a[k]) continue;
			for(int j = 0; j <= dp[y].siz; j++){
				if(!dp[y].a[j]) continue;
				add(ans[y], j * dp[y].a[j] % MOD * ok.a[k] % MOD * inv[j + k] % MOD);
				add(dp[now].a[j + 1], j * dp[y].a[j] % MOD * ok.a[k] % MOD * inv[j + k] % MOD);
			}
		}
		res = res * dp[y];
	}
}
void work(){
	n = read();
	for(int i = 1; i <= n; i++){
		ne[i].clear();
		e[i].clear();
		mxl[i] = 0;
		ans[i] = 0;
	}
	for(int i = 1; i < n; i++){
		int x = read(), y = read();
		ne[x].push_back(y);
		ne[y].push_back(x);
	}
	dfs_mxl(1, 0);
	for(int i = 1; i <= n; i++){
		dp[i].a.resize(mxl[i] + 1);
		dp[i].siz = mxl[i];
		for(int j = 0; j <= mxl[i]; j++){
			dp[i].a[j] = 0;
		}
	}
	dfs(1, 0);
	int res = 0;
	for(int i = 2; i <= n; i++){
		res += siz[i] * (1 - ans[i] + MOD) % MOD;
		res %= MOD;
	}
	cout << res << '\n';
}
signed main(){
#ifdef Air
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
#endif
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	for(int i = 1; i < N; i++){
		inv[i] = quick_pow(i, MOD - 2);
	}
	read();
	int TCS = read();
	while(TCS --){
		work();
	}
	return 0;
}