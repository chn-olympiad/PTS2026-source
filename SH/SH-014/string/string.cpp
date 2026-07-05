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

int TIM;
int id, T, n, K, tid, rt;
int ansID;
int len;
int tmp[100100];
int tr[1100][4];
int pos[1100];
int fail[210];
int num0[210][4];
int num1[210][4];
char ch[210];
queue<int> que;
int tag[20001000];
int dp[20001000];
int fr[20001000];
int val[20001000];
int tot;
int mp[200010000];
//~ unordered_map<int, int> mp[10];

inline int getid(int o, int x, int y, int z) {
	int ss = (z * (K + 1) * (n + 1) + y * (n + 1) + x) * 2 + o;
	return ss;
}

inline void work(int O, int X, int Y, int Z, int o, int ID) {
	Z += num1[X][o];
	Y += num0[X][o];
	Y += Z;
	X = tr[X][o];
	O |= (X == n);
	if (Y > K) {
		return;
	}
	int to = getid(O, X, Y, Z);
	//~ int xx = mp[TIM][to];
	//~ cout << "!" << O << "  "<< X << " " << Y << " " << Z << " " << to << " " << xx << endl;
	//~ if (xx) {
		//~ return;
	//~ }
	int xx = mp[to];
	if (xx % 6 == TIM) {
		return;
	}
	tot++;
	que.push(tot);
	//~ mp[TIM][to] = tot;
	mp[to] = tot * 6 + TIM;
	dp[tot] = dp[ID] + 1;
	fr[tot] = (ID + ID + o);
	val[tot] = to;
	if (O && Y == K) {
		ansID = tot;
	}
	return;
}

int main() {
	//~ cout << sizeof(dp) / 1048576;
	//~ freopen("string7.in", "r", stdin);
	//~ freopen("string7.out", "w", stdout);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	id = read();
	T = read();
	while (T--) {
		TIM++;
		n = read();
		K = read();
		scanf("%s", ch + 1);
		if (n == 1 && ch[1] == '0') {
			printf("Impossible\n");
		} else {
			rt = 0;
			for (int i = 1; i <= n; i++) {
				int x = (ch[i] - '0');
				if (!tr[rt][x]) {
					tr[rt][x] = ++tid;
				}
				rt = tr[rt][x];
				pos[rt] = i;
			}
			for (int i = 0; i <= 1; i++) {
				if (tr[0][i]) {
					fail[tr[0][i]] = 0;
					que.push(tr[0][i]);
				}
			}
			while (!que.empty()) {
				int tt = que.front();
				que.pop();
				for (int i = 0; i <= 1; i++) {
					if (!tr[tt][i]) {
						tr[tt][i] = tr[fail[tt]][i];
					} else {
						fail[tr[tt][i]] = tr[fail[tt]][i];
						que.push(tr[tt][i]);
					}
				}
			}
			for (int i = 0; i <= tid; i++) {
				num0[i][0] = 0;
				num1[i][0] = 0;
				num0[i][1] = 0;
				num1[i][1] = 0;
				if (i < n) {
					if (ch[i + 1] == '0') {
						if (i == n - 1) {
							num0[i][0] = 0;
						} else {
							num0[i][0] = 1;
						}
					} else {
						num1[i][0] = 1;
						if (i == n - 1) {
							num0[i][1] = 0;
						} else {
							num0[i][1] = 1;
						}
					}
				}
				if (i) {
					num0[i][0] += num0[fail[i]][0];
					num0[i][1] += num0[fail[i]][1];
					num1[i][0] += num1[fail[i]][0];
					num1[i][1] += num1[fail[i]][1];
				}
				//~ cout << i << " " << num0[i][0] << " " << num1[i][0] << " " << num0[i][1] << " " << num1[i][1] << " " << fail[i] << endl;
			}
			//~ exit(2);
			ansID = 0;
			rt = getid(0, 0, 0, 0);
			val[1] = rt;
			tot++;
			//~ mp[TIM][rt] = 1;
			mp[rt] = 1 * 6 + TIM;
			dp[tot] = 0;
			fr[tot] = -1;
			que.push(tot);
			while (!que.empty()) {
				int tt = que.front();
				que.pop();
				int O = (val[tt] & 1);
				int X = ((val[tt] >> 1) % (n + 1));
				int Y = ((val[tt] >> 1) / (n + 1) % (K + 1));
				int Z = ((val[tt] >> 1) / (n + 1) / (K + 1));
				//~ if (tot > 8000000) {
					//~ exit(2);
				//~ }
				//~ cout << tot << " " << Y << endl;
				//~ cout << "!!" << O << " " << X << " " << Y << " " << Z << endl;
				//~ if (getid(O, X, Y, Z) != val[tt]) {
					//~ exit(1);
				//~ }
				//~ cout << O << "  "<< X << " " << Y << " " << Z << " " << dp[tt] << endl;
				work(O, X, Y, Z, 0, tt);
				work(O, X, Y, Z, 1, tt);
				if (ansID) {
					break;
				}
			}
			if (!ansID) {
				printf("Impossible\n");
			} else {
				len = 0;
				while (ansID != 1) {
					len++;
					tmp[len] = (fr[ansID] & 1);
					ansID = (fr[ansID] >> 1);
				}
				for (int i = len; i >= 1; i--) {
					putchar(tmp[i] + '0');
				}
				putchar('\n');
			}
			while (!que.empty()) {
				que.pop();
			}
			tot = 0;
		}
		for (int i = 0; i <= tid; i++) {
			pos[i] = 0;
			tr[i][0] = tr[i][1] = 0;
			fail[i] = 0;
		}
		tid = 0;
		//~ cout << MX << endl;
	}
	return 0;
}
