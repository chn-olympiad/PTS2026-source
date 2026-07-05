#include <bits/stdc++.h>
int T, n, m, a[256], b[256], sa[256], f[256][256][256], fr[256][256][256];
int getval(int l, int r) {
	if(l <= r)
		return sa[l - 1] ^ sa[r - 1];
	else
		return sa[r - 1] ^ sa[l - 1] ^ sa[n];
}
int DFS(int i, int j, int k) {
	if(k == i + j + 2)
		k = 0;
	if(i == 0 && j == 0)
		return k == 0;
	if(f[i][j][k] != -1)
		return f[i][j][k];
	int res = 0, from = 0;
	if(k == 0) {
		if(j != 0)
			if(DFS(i, j - 1, i + j))
				res = 1, from = 1;
		if(i != 0)
			if(DFS(i - 1, j, 1))
				res = 1, from = 2;
	} else if(k == i + 1) {
		if(i != 0)
			if(DFS(i - 1, j, i - 1))
				res = 1, from = 1;
		if(j != 0)
			if(DFS(i, j - 1, i + 2))
				res = 1, from = 2;
	} else if(k < i + 1) {
		if(k != 1)
			if(DFS(i - 1, j, k - 2))
				res = 1, from = 1;
		if(k != i)
			if(DFS(i - 1, j, k + 1))
				res = 1, from = 2;
	} else {
		if(k != i + 2)
			if(DFS(i, j - 1, k - 2))
				res = 1, from = 1;
		if(k != i + j + 1)
			if(DFS(i, j - 1, k + 1))
				res = 1, from = 2;
	}
	return fr[i][j][k] = from, f[i][j][k] = res;
}
void DFSg(int i, int j, int k) {
	if(k == i + j + 2)
		k = 0;
	if(i == 0 && j == 0)
		return;
	int res = 0, from = 0;
	if(k == 0) {
		if(j != 0)
			if(DFS(i, j - 1, i + j))
				return printf("2 "), DFSg(i, j - 1, i + j);
		if(i != 0)
			if(DFS(i - 1, j, 1))
				return printf("1 "), DFSg(i - 1, j, 1);
	} else if(k == i + 1) {
		if(i != 0)
			if(DFS(i - 1, j, i - 1))
				return printf("2 "), DFSg(i - 1, j, i - 1);
		if(j != 0)
			if(DFS(i, j - 1, i + 2))
				return printf("1 "), DFSg(i, j - 1, i + 2);
	} else if(k < i + 1) {
		if(k != 1)
			if(DFS(i - 1, j, k - 2))
				return printf("2 "), DFSg(i - 1, j, k - 2);
		if(k != i)
			if(DFS(i - 1, j, k + 1))
				return printf("1 "), DFSg(i - 1, j, k + 1);
	} else {
		if(k != i + 2)
			if(DFS(i, j - 1, k - 2))
				return printf("2 "), DFSg(i, j - 1, k - 2);
		if(k != i + j + 1)
			if(DFS(i, j - 1, k + 1))
				return printf("1 "), DFSg(i, j - 1, k + 1);
	}
}
bool constr(int l, int r) {
	if(l <= r)
		return DFS(r - l - 1, l - 1 + n - r, n - l + 1);
	else
		return DFS(n - l + r - 1, l - r - 1, n - l + 1);
}
void print(int l, int r) {
	if(l <= r)
		DFSg(r - l - 1, l - 1 + n - r, n - l + 1);
	else
		DFSg(n - l + r - 1, l - r - 1, n - l + 1);
}
int main() {
	freopen("night.in", "rb", stdin);
	freopen("night.out", "wb", stdout);
	for(int i = 0; i < 256; i++)
		for(int j = 0; j < 256; j++)
			for(int k = 0; k < 256; k++)
				f[i][j][k] = -1;
	for(scanf("%*d%d", &T); T--; ) {
		scanf("%d%d", &n, &m);
		for(int i = 1; i <= n; i++)
			scanf("%d", &a[i]), sa[i] = sa[i - 1] ^ a[i];
		for(int i = 1; i <= m; i++)
			scanf("%d", &b[i]);
		if(n <= 16 && m <= 16) {
			int u = n - m, c[64], h, e, ans = -1;
			for(int i = 0; i < 1 << u; i++) {
				h = e = 24;
				for(int j = 1; j <= n; j++)
					c[e++] = a[j];
				for(int j = 0; j < u; j++)
					if(i >> j & 1)
						c[--h] = c[e - 1] ^ c[e - 2], e -= 2;
					else
						c[e++] = c[h] ^ c[h + 1], h += 2;
				bool flag = true;
				for(int j = 1; j <= m; j++)
					if(c[h + j - 1] != b[j])
						flag = false;
				if(flag)
					ans = i, i = 1 << u;
			}
			if(ans == -1)
				printf("No\n");
			else {
				printf("Yes\n");
				for(int i = 0; i < u; i++)
					printf("%d ", 1 + (ans >> i & 1));
				printf("\n");
			}
		} else if(m == 1) {
			int sum = 0;
			for(int i = 1; i <= n; i++)
				sum ^= a[i];
			if(sum != b[1])
				printf("No\n");
			else {
				printf("Yes\n");
				for(int i = 1; i < n; i++)
					printf("%d ", 1);
				printf("\n");
			}
		} else if(m == 2) {
			bool flag = false;
			for(int i = 1; i <= n; i++)
				for(int j = 1; j <= n; j++)
					if(i != j)
						if(b[1] == getval(i, j) && b[2] == getval(j, i) && constr(i, j))
							flag = true, printf("Yes\n"), print(i, j), printf("\n");
			if(flag == false)
				printf("No\n");
		} else
			printf("No\n");
	}
	return 0;
}
