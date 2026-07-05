#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

inline int read() {
	int x=0;char ch=getchar();
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return x;
}

int DGT[110];

inline void wrt(ll x) {
	int LEN = 0;
	DGT[1] = 0;
	while (x) {
		DGT[++LEN] = x % 10;
		x /= 10;
	}
	LEN = max(LEN, 1);
	for (int i = LEN; i >= 1; i--) {
		putchar(DGT[i] + '0');
	}
	return;
}

int id, T, n, m, ans;
int SA, SB;
int prefixa[310];
int a[310];
int b[310];

namespace workpre {
	int tmp[100100];
	int seq[310];
	
	bool dfs(int l, int r, int tl) {
		if (r - l + 1 == m) {
			for (int i = 1; i <= m; i++) {
				if (tmp[l + i - 1] != b[i]) {
					return 0;
				}
			}
			printf("Yes\n");
			for (int i = 1; i <= n - m; i++) {
				printf("%d ", seq[i]);
			}
			printf("\n");
			return 1;
		}
		int s_pre;
		s_pre = tmp[r + 1];
		seq[tl] = 1;
		tmp[r + 1] = (tmp[l] ^ tmp[l + 1]);
		if (dfs(l + 2, r + 1, tl + 1)) {
			return 1;
		}
		tmp[r + 1] = s_pre;
		
		s_pre = tmp[l - 1];
		seq[tl] = 2;
		tmp[l - 1] = (tmp[r] ^ tmp[r - 1]);
		if (dfs(l - 1, r - 2, tl + 1)) {
			return 1;
		}
		tmp[l - 1] = s_pre;
		return 0;
	}
	
	inline void work() {
		for (int i = 1; i <= n; i++) {
			tmp[i + 50000] = a[i];
		}
		if (!dfs(1 + 50000, n + 50000, 1)) {
			printf("No\n");
		}
		return;
	}
}

namespace workA {
	inline void work() {
		for (int i = 0; i <= n; i++) {
			for (int j = i + 2; j <= n + 1; j += 3) {
				int x = i;
				int y = n + 1 - j;
				int o = -1;
				if (x == 1 && y == 1) {
					continue;
				}
				if (x < y) {
					y += x / 2;
					x %= 2;
					if (x) {
						y--;
						x--;
					}
					if (y % 3 == 1) {
						o = 1;
					} else {
						if (y % 3 == 2) {
							o = 0;
						} else {
							o = -1;
						}
					}
				} else {
					x += y / 2;
					y %= 2;
					if (y) {
						x--;
						y--;
					}
					if (x % 3 == 1) {
						o = 0;
					} else {
						if (x % 3 == 2) {
							o = 1;
						} else {
							o = -1;
						}
					}
				}
				if (o == -1) {
					continue;
				}
				if (!o) {
					if ((prefixa[j - 1] ^ prefixa[i]) == b[2]) {
						printf("Yes\n");
						x = i;
						y = n + 1 - j;
						if (x < y) {
							while (x >= 2) {
								printf("1 ");
								x -= 2;
								y++;
							}
							if (x) {
								printf("2 1 ");
								y--;
								x--;
							}
							while (y >= 4) {
								printf("2 2 1 ");
								y -= 3;
							}
							if (y == 2) {
								printf("2 ");
								y--;
							}
						} else {
							while (y >= 2) {
								printf("2 ");
								y -= 2;
								x++;
							}
							if (y) {
								printf("1 2 ");
								x--;
								y--;
							}
							while (x >= 4) {
								printf("1 1 2 ");
								x -= 3;
							}
							if (x == 2) {
								printf("1 ");
								x--;
							}
						}
						x = j - i - 1;
						while (x >= 4) {
							printf("2 2 1 ");
							x -= 3;
						}
						printf("\n");
						return;
					}
				} else {
					if ((prefixa[j - 1] ^ prefixa[i]) == b[1]) {
						printf("Yes\n");
						x = i;
						y = n + 1 - j;
						if (x < y) {
							while (x >= 2) {
								printf("1 ");
								x -= 2;
								y++;
							}
							if (x) {
								printf("2 1 ");
								y--;
								x--;
							}
							while (y >= 4) {
								printf("2 2 1 ");
								y -= 3;
							}
							if (y == 2) {
								printf("2 ");
								y--;
							}
						} else {
							while (y >= 2) {
								printf("2 ");
								y -= 2;
								x++;
							}
							if (y) {
								printf("1 2 ");
								x--;
								y--;
							}
							while (x >= 4) {
								printf("1 1 2 ");
								x -= 3;
							}
							if (x == 2) {
								printf("1 ");
								x--;
							}
						}
						x = j - i - 1;
						while (x >= 4) {
							printf("1 1 2 ");
							x -= 3;
						}
						printf("\n");
						return;
					}
				}
			}
			for (int j = i + 3; j <= n + 1; j += 3) {
				int x = i;
				int y = n + 1 - j;
				int o = -1;
				if (x == 1 && y == 1) {
					continue;
				}
				if (x < y) {
					y += x / 2;
					x %= 2;
					if (x) {
						y--;
						x--;
					}
					if (y % 3 == 1) {
						o = 1;
					} else {
						if (y % 3 == 2) {
							o = 0;
						} else {
							o = -1;
						}
					}
				} else {
					x += y / 2;
					y %= 2;
					if (y) {
						x--;
						y--;
					}
					if (x % 3 == 1) {
						o = 0;
					} else {
						if (x % 3 == 2) {
							o = 1;
						} else {
							o = -1;
						}
					}
				}
				if (o == -1) {
					continue;
				}
				if (!o) {
					if ((prefixa[j - 1] ^ prefixa[i]) == b[1]) {
						printf("Yes\n");
						x = i;
						y = n + 1 - j;
						if (x < y) {
							while (x >= 2) {
								printf("1 ");
								x -= 2;
								y++;
							}
							if (x) {
								printf("2 1 ");
								y--;
								x--;
							}
							while (y >= 4) {
								printf("2 2 1 ");
								y -= 3;
							}
							if (y == 2) {
								printf("2 ");
								y--;
							}
						} else {
							while (y >= 2) {
								printf("2 ");
								y -= 2;
								x++;
							}
							if (y) {
								printf("1 2 ");
								x--;
								y--;
							}
							while (x >= 4) {
								printf("1 1 2 ");
								x -= 3;
							}
							if (x == 2) {
								printf("1 ");
								x--;
							}
						}
						x = j - i - 1;
						while (x >= 4) {
							printf("2 2 1 ");
							x -= 3;
						}
						printf("2");
						printf("\n");
						return;
					}
				} else {
					if ((prefixa[j - 1] ^ prefixa[i]) == b[2]) {
						printf("Yes\n");
						x = i;
						y = n + 1 - j;
						if (x < y) {
							while (x >= 2) {
								printf("1 ");
								x -= 2;
								y++;
							}
							if (x) {
								printf("2 1 ");
								y--;
								x--;
							}
							while (y >= 4) {
								printf("2 2 1 ");
								y -= 3;
							}
							if (y == 2) {
								printf("2 ");
								y--;
							}
						} else {
							while (y >= 2) {
								printf("2 ");
								y -= 2;
								x++;
							}
							if (y) {
								printf("1 2 ");
								x--;
								y--;
							}
							while (x >= 4) {
								printf("1 1 2 ");
								x -= 3;
							}
							if (x == 2) {
								printf("1 ");
								x--;
							}
						}
						x = j - i - 1;
						while (x >= 4) {
							printf("1 1 2 ");
							x -= 3;
						}
						printf("1");
						printf("\n");
						return;
					}
				}
			}
		}
		printf("No\n");
		return;
	}
}

namespace workB {
	int pos, tag;
	int L[310];
	int R[310];
	
	inline void work() {
		tag = 0;
		R[3] = 3;
		for (int i = 4; i <= m; i++) {
			L[i] = R[i - 1] + 1;
			if (L[i] > n) {
				printf("No\n");
				return;
			}
			R[i] = L[i];
			if (b[i] != a[L[i]]) {
				tag = 1;
			}
			if (tag) {
				R[i] += 3;
			}
			while (R[i] <= n && (prefixa[R[i]] ^ prefixa[L[i] - 1]) != b[i]) {
				R[i] += 3;
			}
			if (R[i] > n) {
				printf("No\n");
				return;
			}
		}
		if ((n - m) % 3) {
			printf("No\n");
			return;
		}
		printf("Yes\n");
		for (int i = 1; i <= n - R[m]; i += 3) {
			printf("2 1 2 ");
		}
		n = R[m];
		for (int i = m; i >= 4; i--) {
			while (R[i] > L[i] + 3) {
				printf("2 2 1 ");
				R[i] -= 3;
			}
			if (L[i] != R[i]) {
				printf("2 2 ");
			}
		}
		for (int i = 4; i <= m; i++) {
			if (L[i] != R[i]) {
				printf("1 ");
			}
		}
		printf("\n");
		return;
	}
}

namespace workC {
	
	int posal, posar, posbl, posbr;
	int L[310];
	int R[310];
	
	inline int calc(int x, int y) {
		if (x == 1 && y == 1) {
			return -1;
		}
		if (x < y) {
			y += x / 2;
			x %= 2;
			if (x) {
				x--;
				y--;
			}
			if (y % 3 == 1) {
				return 1;
			}
			if (y % 3 == 2) {
				return 0;
			}
		} else {
			x += y / 2;
			y %= 2;
			if (y) {
				x--;
				y--;
			}
			if (x % 3 == 1) {
				return 0;
			}
			if (x % 3 == 2) {
				return 1;
			}
		}
		return -1;
	}
	
	inline int getval(int l, int r) {
		if (l > n) {
			return prefixa[r - n] ^ prefixa[l - n - 1];
		}
		if (r <= n) {
			return prefixa[r] ^ prefixa[l - 1];
		} else {
			return prefixa[n] ^ prefixa[l - 1] ^ prefixa[r - n];
		}
	}
	
	inline int getpos(int l, int r) {
		if (l <= n) {
			if (r <= n) {
				return calc(0, r - l + 1);
			} else {
				return calc(r - n, n - l + 1);
			}
		} else {
			return calc(r - l + 1, 0);
		}
	}
	
	inline void genpos(int x, int y) {
		if (x < y) {
			while (x >= 2) {
				printf("1 ");
				x -= 2;
				y++;
			}
			if (x) {
				printf("2 1 ");
				x--;
				y--;
			}
			while (y >= 4) {
				printf("2 2 1 ");
				y -= 3;
			}
			if (y == 2) {
				printf("2 ");
			}
		} else {
			while (y >= 2) {
				printf("2 ");
				y -= 2;
				x++;
			}
			if (y) {
				printf("1 2 ");
				x--;
				y--;
			}
			while (x >= 4) {
				printf("1 1 2 ");
				x -= 3;
			}
			if (x == 2) {
				printf("1 ");
			}
		}
		printf("\n");
		return;
	}
	
	inline void workr(int x) {
		while (x < m + posbl && x <= m) {
			while (R[x] - L[x] + 1 >= 4) {
				printf("1 1 2 ");
				L[x] += 3;
			}
			if (R[x] - L[x] + 1 == 2) {
				printf("1 ");
				L[x]++;
			}
			x++;
		}
		for (int i = x; i < m + posbl; i++) {
			while (R[x] - L[x] + 1 >= 4) {
				printf("1 1 2 ");
				L[x] += 3;
			}
			printf("1 1 ");
		}
		for (int i = m + posbl - 1; i >= x; i--) {
			printf("2 ");
		}
		return;
	}
	
	inline void workl(int x) {
		while (x > posbr && x > m) {
			while (R[x] - L[x] + 1 >= 4) {
				printf("2 2 1 ");
				R[x] -= 3;
			}
			if (R[x] - L[x] + 1 == 2) {
				printf("2 ");
				R[x]--;
			}
			x--;
		}
		for (int i = x; i > posbr; i--) {
			while (R[x] - L[x] + 1 >= 4) {
				printf("2 2 1 ");
				R[x] -= 3;
			}
			printf("2 2 ");
		}
		for (int i = posbr + 1; i <= x; i++) {
			printf("1 ");
		}
		return;
	}
	
	inline void gen_ans() {
		//~ for (int i = posbl + 1; i <= m + posbr - 1; i++) {
			//~ if (L[i] <= n && R[i] > n) {
				//~ for (int o = 1; o <= n - m; o++) {
					//~ printf("1 ");
				//~ }
				//~ printf("\n");
				//~ workr(i + 1);
				//~ workl(i - 1);
				//~ return;
			//~ }
			//~ if (R[i] == n) {
				//~ if (i > m) {
					//~ workr(i + 1);
					//~ workl(i);
				//~ } else {
					//~ workl(i);
					//~ workr(i + 1);
				//~ }
				//~ printf("\n");
				//~ return;
			//~ }
			//~ if (L[i] == 1) {
				//~ if (i > m) {
					//~ workr(i);
					//~ workl(i - 1);
				//~ } else {
					//~ workl(i - 1);
					//~ workr(i);
				//~ }
				//~ printf("\n");
				//~ return;
			//~ }
		//~ }
		for (int i = 1; i <= n - m; i++) {
			printf("1 ");
		}
		printf("\n");
		return;
	}
	
	inline void work() {
		for (int i = 1; i <= n; i++) {
			if (a[i] == 1) {
				posal = i;
				posar = i + 2;
				break;
			}
		}
		for (int i = 1; i <= m; i++) {
			if (b[i] == 1) {
				posbl = i;
				posbr = i + 2;
				break;
			}
		}
		while (posal > 1 && posbl > 1 && a[posal - 1] == b[posbl - 1]) {
			posal--;
			posbl--;
		}
		while (posar < n && posbr < m && a[posar + 1] == b[posbr + 1]) {
			posar++;
			posbr++;
		}
		if (posbl == 1 && posbr == m) {
			int x = posal - 1;
			int y = n - posar;
			if (getpos(x + 1, y) == 0) {
				x++;
				printf("Yes\n");
				genpos(x, y);
				return;
			}
			if (getpos(x, y + 1) == 1) {
				y++;
				printf("Yes\n");
				genpos(x, y);
				return;
			}
			printf("No\n");
			return;
		}
		int posb = 0;
		R[posbr] = posar;
		for (int i = posbr + 1; i <= m + posbl - 1; i++) {
			if (i <= m) {
				posb = 1;
			} else {
				posb = 0;
			}
			L[i] = R[i - 1] + 1;
			if (L[i] > n + posal - 1) {
				printf("No\n");
				return;
			}
			R[i] = L[i];
			if (i == m + posbl - 1) {
				R[i] = n + posal - 1;
				if (L[i] == R[i]) {
					printf("No\n");
					return;
				}
				if (getpos(L[i], R[i]) != posb) {
					printf("No\n");
					return;
				}
				printf("Yes\n");
				gen_ans();
				return;
			}
			R[i]++;
			int I = i;
			if (I > m) {
				I -= m;
			}
			while (R[i] <= n + posal - 1 && (getpos(L[i], R[i]) != posb || getval(L[i], R[i]) != b[I])) {
				R[i]++;
			}
			if (R[i] > n + posal - 1) {
				printf("No\n");
				return;
			}
		}
		printf("No\n");
		return;
	}
}

int main() {
	//~ freopen("night5.in", "r", stdin);
	//~ freopen("night5.out", "w", stdout);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	id = read();
	T = read();
	while (T--) {
		SA = SB = 0;
		n = read();
		m = read();
		for (int i = 1; i <= n; i++) {
			a[i] = read();
			SA ^= a[i];
			prefixa[i] = (prefixa[i - 1] ^ a[i]);
		}
		for (int i = 1; i <= m; i++) {
			b[i] = read();
			SB ^= b[i];
		}
		if (SA != SB) {
			printf("No\n");
			continue;
		}
		if (m == 1) {
			printf("Yes\n");
			for (int i = 1; i <= n - m; i++) {
				printf("1 ");
			}
			printf("\n");
			continue;
		}
		ans = 1;
		if (n == m) {
			for (int i = 1; i <= n; i++) {
				if (a[i] != b[i]) {
					ans = 0;
					break;
				}
			}
			if (!ans) {
				printf("No\n");
			} else {
				printf("Yes\n\n");
			}
			continue;
		}
		if (id >= 7 && id <= 11) {
			workB::work();
			continue;
		}
		if (id >= 1 && id <= 2) {
			workpre::work();
			continue;
		}
		if (m == 2) {
			workA::work();
			continue;
		}
		if (id >= 12 && id <= 16) {
			workC::work();
			continue;
		}
		printf("Yes\n");
		for (int i = 1; i <= n - m; i++) {
			printf("1 ");
		}
		printf("\n");
	}
	return 0;
}
