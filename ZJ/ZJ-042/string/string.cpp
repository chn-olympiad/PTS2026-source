#include <bits/stdc++.h>
int T, n, k, xdk, dk[256][2], di[256][2], dm[256][2], f[2][256][80][3072], fr[2][256][80][3072];
int combineto(int i, int j, int dk, int rk, int u) {
	return i | j << 1 | dk << 9 | rk << 16 | u << 28;
}
void splitto(int v, int &i, int &j, int &dk, int &rk, int &u) {
	i = v & 1, j = v >> 1 & 255, dk = v >> 9 & 127, rk = v >> 16 & 4095, u = v >> 28;
}
char s[256];
void KMP() {
	for(int i = 0; i <= n; i++) {
		int t[3] = {0, 0, 0}, e[3] = {0, 0, 0};
		for(int j = 0; j <= i; j++)
			if(j == 0 || memcmp(s + 1, s + i - j + 1, j) == 0)
				t[s[j + 1] - '0']++, e[s[j + 1] - '0'] = j + 1;
		dk[i][0] = t[0] + t[1], di[i][0] = t[1], dm[i][0] = e[0],
		dk[i][1] = t[1], di[i][1] = 0, dm[i][1] = e[1];
		for(int j = 0; j <= i; j++)
			if(j == n - 1)
				if(j == 0 || memcmp(s + 1, s + i - j + 1, j) == 0)
					dk[i][s[j + 1] - '0']--;
	//	printf(
	//		"i=%d #%d #%d [%d %d %d] [%d %d %d]\n", i,
	//		t[0], t[1],
	//		dk[i][0], di[i][0], dm[i][0],
	//		dk[i][1], di[i][1], dm[i][1]
	//	);
	}
}
int main() {
	freopen("string.in", "rb", stdin);
	freopen("string.out", "wb", stdout);
	for(scanf("%*d%d", &T); T--; ) {
		scanf("%d%d%s", &n, &k, s + 1), s[n + 1] = '2',
		KMP(), xdk = ceil(sqrt(k * 2));
		for(int i = 0; i <= 1; i++)
			for(int j = 0; j <= n; j++)
				for(int dk = 0; dk <= xdk; dk++)
					for(int o = 0; o <= k; o++)
						f[i][j][dk][o] = 998244353;
		std::queue<int> q;
		f[0][0][0][k] = 0, q.push(combineto(0, 0, 0, k, 0));
		int ans = -1;
		while(!q.empty()) {
			int i, j, dk, rk, tmp;
			splitto(q.front(), i, j, dk, rk, tmp), q.pop();
			if(rk == 0 && i == 1) {
				ans = combineto(i, j, dk, rk, 0);
				break;
			}
			int ti, tj, tdk, trk;
			tj = dm[j][0], tdk = dk + di[j][0],
			trk = rk - dk - ::dk[j][0], ti = i || tj == n;
			if(tdk <= xdk && trk >= 0 && f[ti][tj][tdk][trk] > f[i][j][dk][rk] + 1)
				f[ti][tj][tdk][trk] = f[i][j][dk][rk] + 1,
				fr[ti][tj][tdk][trk] = combineto(i, j, dk, rk, 0),
				q.push(combineto(ti, tj, tdk, trk, 0));
			tj = dm[j][1], tdk = dk + di[j][1],
			trk = rk - dk - ::dk[j][1], ti = i || tj == n;
			if(tdk <= xdk && trk >= 0 && f[ti][tj][tdk][trk] > f[i][j][dk][rk] + 1)
				f[ti][tj][tdk][trk] = f[i][j][dk][rk] + 1,
				fr[ti][tj][tdk][trk] = combineto(i, j, dk, rk, 1),
				q.push(combineto(ti, tj, tdk, trk, 0));
		}
		if(ans == -1)
			printf("Impossible\n");
		else {
			int p = ans;
			std::string res;
			while(p != combineto(0, 0, 0, k, 0)) {
				int i, j, dk, rk, tmp;
				splitto(p, i, j, dk, rk, tmp),
				tmp = fr[i][j][dk][rk],
				res += "01"[tmp >> 28],
				p = tmp & 268435455;
			}
			std::reverse(res.begin(), res.end());
			printf("%s\n", res.c_str());
		}
	}
	return 0;
}
