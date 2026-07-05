// Calm down.
// Think TWICE, code ONCE.
#include<bits/stdc++.h>
#define pb push_back
#define popcount __builtin_popcountll
#define debug printf("Passed line %d\n", __LINE__)
#define bit bitset<M>

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void read(T &x){
	x = 0; bool F = 0; char c = getchar();
	for (;!isdigit(c);c = getchar()) if (c == '-') F = 1;
	for (;isdigit(c);c = getchar()) x = x*10+(c^48);
	if (F) x = -x;
}

template<typename T1, typename ...T2> inline void read(T1 &x, T2 &...y){read(x), read(y...);}

inline void Get(char &c){do{c = getchar();} while (!isdigit(c));}

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 1350, M = 2010;
bit dp[M][N][2];
int n, f, tot, ch[N][2], to[N][2], small[N], add[N], End[N]; // ch: son  to: for dp
string s[N];
char c[N];

inline void Try(int &x){if (!x) x = ++tot;}

inline void insert(string t, int flag){
	int p = 1, k, len = 0;
	for (auto x: t){
		k = x-'0';
		if (flag) Try(ch[p][0]), Try(ch[p][1]);
		else Try(ch[p][k]);
		if (flag){
			if (k) small[ch[p][0]] = 1;
			len++, checkmin(len, (int)t.length()-1);
			add[ch[p][k]] = len;
		}
		p = ch[p][k];
	}
	End[p] = flag;
}

inline int Go(string t){
	int p = 1, k;
	for (auto x: t){
		k = x-'0';
		if (ch[p][k]) p = ch[p][k];
		else return p;
	}
	return p;
}

inline void Do(int i, int j, int k, const bit &x){
	int cost = small[j] ? i : add[j];
	k |= End[j];
	dp[i][j][k] |= (x<<cost);
}

int C;

inline bool check(int i, int j, int k, int J, int K, int F, const bit &x){
	int cost = small[j] ? i : add[j]; C = cost;
	k |= End[j];
	if (j == J && k == K){
		if (F>=cost && x[F-cost]) return 1;
	}
	return 0;
}

void Find(int i, int J, int K, int f){
	if (!i) return;
	for (int j = 1;j<=tot;j++){
		for (int k = 0;k<2;k++){
			for (int t = 0;t<2;t++){
				if (check(i, to[j][t], k, J, K, f, dp[i-1][j][k])){
					printf("%d", t);
					Find(i-1, j, k, f-C);
					return;
				}
			}
		}
	}
}

inline void solve2(){
	read(n, f); tot = 1; memset(ch, 0, sizeof(ch));
	memset(add, 0, sizeof(add)), memset(small, 0, sizeof(small)), memset(End, 0, sizeof(End));
	for (int i = 1;i<=n;i++) Get(c[i]);
	if (n == 1 && c[1] == 0){printf("Impossible\n"); return;}
	string t;
	for (int i = n;i>=1;i--){
		t = c[i]+t;
		insert(t, (i == 1));
	}
	for (int i = 1;i<=tot;i++){
		if (ch[i][0]) s[ch[i][0]] = s[i]+'0', small[ch[i][0]] |= small[i], checkmax(add[ch[i][0]], add[i]);
		if (ch[i][1]) s[ch[i][1]] = s[i]+'1', small[ch[i][1]] |= small[i], checkmax(add[ch[i][1]], add[i]);
	}
	for (int i = 1;i<=tot;i++){
		to[i][0] = Go('0'+s[i]), to[i][1] = Go('1'+s[i]);
	}
	dp[0][1][0][0] = 1;
	for (int i = 1;i<M-2;i++){ // len
		for (int j = 1;j<=tot;j++){
			for (int k = 0;k<2;k++){
				if (!dp[i-1][j][k].any()) continue;
				if (dp[i-1][j][1][f]){
					Find(i-1, j, 1, f); printf("\n");
					return;
				}
				for (int t = 0;t<2;t++){
					Do(i, to[j][t], k, dp[i-1][j][k]);
				}
			}
		}
	}
	printf("Impossible\n");
}

inline void solve(){
	solve2();
	for (int i = 0;i<M;i++){
		for (int j = 1;j<=tot;j++){
			dp[i][j][0].reset(), dp[i][j][1].reset();
		}
	}
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, t; read(c, t); while (t--) solve();
	return 0;
}