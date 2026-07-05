#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5200 , mod = 998244353;
bool beg;
int n , ans;
vector<int> e[N];
int f[N][N] , siz[N];
void add(int &x , int y) { x = (x + y) % mod; }
int pr[N][N] , spr[N] , tmp[N];
int fpow(int x , int y) {
	int s = 1;
	while(y) {
		if(y & 1) s = s * x % mod;
		x = x * x % mod; y >>= 1;
	}
	return s;
}
set<int> s[N];
int pp[N] , inv[N];
bool ed;
void dfs(int x , int fa) {
	s[x].erase(fa);
	for(auto y : s[x]) e[x].push_back(y);
	siz[x] = 0;
	for(auto y : e[x]) {
		if(y != fa) dfs(y , x) , siz[x] += siz[y];
	}
	if(!siz[x]) { siz[x] = 1; f[x][1] = 1; return ; }
	pr[0][0] = 1;
	spr[0] = 0;
	int P = e[x].size();
	for(int i = 1 , y;i <= (int)e[x].size();i ++) {
		y = e[x][i - 1];
		spr[i] = spr[i - 1] + siz[y];
		for(int A = 0;A <= spr[i];A ++) pr[i][A] = 0;
		for(int A = 0;A <= spr[i - 1];A ++)
			for(int B = 1;B <= siz[y];B ++)
				add(pr[i][A + B] , pr[i - 1][A] * f[y][B]);
	}
//	for(int i = 1;i <= siz[x];i ++) cerr << pr[P][i] << " "; cerr << "\n";
	for(int i = 1 , y;i <= (int)e[x].size();i ++) {
		y = e[x][i - 1];
		int R = siz[y];
		while(!f[y][R]) R --;
		for(int j = 0;j <= siz[x] - siz[y];j ++) tmp[j] = 0;
		for(int j = 0;j <= siz[x];j ++) pp[j] = pr[P][j];
		int Inv = fpow(f[y][R] , mod - 2);
		for(int j = siz[x] - siz[y];j >= 0;j --) {
			tmp[j] = pp[R + j] * Inv % mod;
			for(int k = 1;k <= siz[y];k ++) add(pp[j + k] , -tmp[j] * f[y][k]);
		}
		for(int j = 0;j <= siz[x] - siz[y];j ++)
			for(int k = 1 , F;k <= siz[y];k ++) {
				if(!tmp[j] || !f[y][k]) continue;
				F = tmp[j] * k % mod * inv[k + j] % mod * f[y][k] % mod;
				add(ans , (siz[x] - siz[y]) * F);
				add(f[x][k + 1] , F);
			}
	}
	siz[x] ++;
//	cerr << x << "\n";
//	for(int i = 1;i <= siz[x];i ++) cerr << f[x][i] << " "; cerr << "\n";
}

signed main() {
//	cerr << (&ed - &beg) * 1.0 / 1024 / 1024 << "\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
//	cerr << (3 * fpow(5 , mod - 2) + 4 + 5 * fpow(4 , mod - 2)) % mod <<"\n";
	int c , T; cin >> c >> T;
	while(T --) {
		cin >> n;
		ans = 0;
		for(int i = 1;i <= n;i ++) inv[i] = fpow(i , mod - 2);
		for(int i = 1;i <= n;i ++) {
			e[i].clear(); s[i].clear();
			for(int j = 0;j <= n;j ++) f[i][j] = 0;
		}
		for(int i = 1 , u , v;i < n;i ++) {
			cin >> u >> v;
			s[u].insert(v); s[v].insert(u);
		}
		dfs(1 , 0);
		cout << (ans + mod) % mod << "\n";
	}
	return 0;
} 
