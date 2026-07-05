#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll read() {
	ll ret = 0 ,f = 1; char ch = getchar();
	while (ch < '0' || ch > '9' ) f = (ch == '-' ? -f : f) ,ch = getchar();
	while (ch >= '0' && ch <= '9') ret = ret * 10 + ch - '0' ,ch = getchar();
	return ret * f;
}

const int N = 5010;
const int mod = 998244353;

int n ,c ,T;
int len[N] ,slen[N] ,siz[N];
ll f[N][N] ,g[N][N] ,h[N][N] ,tmp[N] ,ans;
vector<int> G[N];

ll qpow(ll a ,ll b = mod - 2) {
	ll res = 1;
	for (;b;b >>= 1 ,a = a * a % mod) if (b & 1) res = res * a % mod;
	return res;
}

void DP(int u ,int par) {
	vector<int> son; len[u] = siz[u] = 1;
	for (auto v : G[u])
		if (v != par)
			DP(v ,u) ,son.push_back(v) ,
			len[u] = max(len[u] ,len[v] + 1) ,siz[u] += siz[v]; 
	
	int m = son.size();
	
	if (m == 0) return f[u][1] = 1 ,void();
	
	slen[0] = len[son[0]];
	for (int i = 1;i < m;i++) slen[i] = slen[i - 1] + len[son[i]];
	
	for (int i = 1;i <= len[u];i++) f[u][i] = 0;
	for (int i = 0;i < m;i++)
		for (int j = 1;j <= slen[m - 1];j++)
			g[i][j] = h[i][j] = 0;
	
	if (m == 1) { //特殊处理  
		for (int i = 1;i <= len[son[0]];i++) f[u][i + 1] = f[son[0]][i];
		return ;
	}
	
	
	//预处理 f 和 g 
	for (int i = 1;i <= len[son[0]];i++) g[0][i] = f[son[0]][i];
	for (int i = 1;i < m;i++) {
		for (int j = 1;j <= slen[i];j++) tmp[j] = 0;
		
		for (int j = slen[i - 1];j >= 1;j--)
			for (int k = len[son[i]];k >= 1;k--)
				tmp[j + k] = (tmp[j + k] + g[i - 1][j] * f[son[i]][k]) % mod;
		
		for (int j = 1;j <= slen[i];j++) g[i][j] = tmp[j];
	}
	
	for (int i = 1;i <= len[son[m - 1]];i++) h[m - 1][i] = f[son[m - 1]][i];
	for (int i = m - 2;i >= 0;i--) {
		for (int j = 1;j <= slen[m - 1] - slen[i - 1];j++) tmp[j] = 0;
		
		for (int j = slen[m - 1] - slen[i];j >= 1;j--)
			for (int k = len[son[i]];k >= 1;k--)
				tmp[j + k] = (tmp[j + k] + h[i + 1][j] * f[son[i]][k]) % mod;
		
		for (int j = 1;j <= slen[m - 1] - slen[i - 1];j++) h[i][j] = tmp[j];
	}
	
	//最重要的一部分 
	for (int i = 0;i < m;i++) {
		for (int j = 1;j <= slen[m - 1] - len[son[i]];j++)
			if (i == 0) tmp[j] = h[1][j];
			else if (i == m - 1) tmp[j] = g[m - 2][j];
			else tmp[j] = 0;
		
		if (i > 0 && i < m - 1)
			for (int j = 1;j <= slen[i - 1];j++)
				for (int k = 1;k <= slen[m - 1] - slen[i];k++)
					tmp[j + k] = (tmp[j + k] + g[i - 1][j] * h[i + 1][k]) % mod;
		
		// 贡献到 ans
		for (int j = 1;j <= len[son[i]];j++)
			for (int k = 1;k <= slen[m - 1] - len[son[i]];k++) {
				ans = (ans + 1LL * k * siz[son[i]] % mod * tmp[k] % mod * f[son[i]][j] % mod * qpow(j + k)) % mod;
			}
		
		// 转移 f
		for (int j = 1;j <= len[son[i]];j++)
			for (int k = 1;k <= slen[m - 1] - len[son[i]];k++)
				f[u][j + 1] = (f[u][j + 1] + 1LL * j * tmp[k] % mod * f[son[i]][j] % mod * qpow(j + k)) % mod; 
	}
}

int main() {
	freopen("recollector.in" ,"r" ,stdin);
	freopen("recollector.out" ,"w" ,stdout);
	c = read() ,T = read();
	
	while (T--) {
		n = read();
		
		for (int i = 1 ,u ,v;i < n;i++)
			u = read() ,v = read() ,
			G[u].push_back(v) ,G[v].push_back(u);
		
		ans = 0;
		DP(1 ,0); 
		
		printf("%lld\n",ans);
		
		for (int i = 1;i <= n;i++) G[i].clear();
	}
	
	return 0;
}
//最后一个大样例 6s，祈求 CCF 评测机神力吧！ 
