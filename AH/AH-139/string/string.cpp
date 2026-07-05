#include<bits/stdc++.h>
using namespace std;

const int MAXN = 51;
const int MAXK = 2001;

struct State{
	int is;
	int mat, inc, cnt;
};

int c, T;
int n, k;
char s[MAXN];
int mx[MAXN];

State pre[2][MAXN][MAXN][MAXK];
int prech[2][MAXN][MAXN][MAXK];

int sum[MAXN][2];
int add[MAXN][MAXN];
int trans[MAXN][2];

int dis[2][MAXN][MAXN][MAXK];

State Make_State(int a, int x, int y, int z) {
	State t = (State) {a, x, y, z};
	return t;
}

void Out(State now) {
	if (now.mat + now.inc + now.cnt == 0) return;
	Out(pre[now.is][now.mat][now.inc][now.cnt]);
	putchar( prech[now.is][now.mat][now.inc][now.cnt] + 48 );
}

int Query(int l1, int r1, int l2, int r2) {
	return add[r1][r2] - add[r1][l2 - 1] - add[l1 - 1][r2] + add[l1 - 1][l2 - 1];
}

int BFS() {
	memset( dis, -1, sizeof(dis) );
	queue<State> Q;
	Q.push( Make_State(0, 0, 0, 0) );
	dis[0][0][0][0] = 0;
	
	while ( !Q.empty() ) {
		State st = Q.front();
		Q.pop();
		//Out(st);
		//cout << endl;
		//cout << st.mat << " " << st.inc << " " << st.cnt << " " << dis[st.mat][st.inc][st.cnt] << endl;
		
		for (int ins = 0; ins <= 1; ++ins) {
			int len = dis[st.is][st.mat][st.inc][st.cnt];
			if ( len > 2 * max(n, k) ) return 0;
			
			int is1 = st.is;
			int mat1 = trans[st.mat][ins], inc1 = st.inc + sum[st.mat][ins], cnt1 = st.cnt + inc1;
			//cout << ins << " " << cnt1 << endl;
			if (st.mat + 1 > mat1) {
				cnt1 += Query(1, st.mat + 1 - mat1, 1, st.mat);
				//cout << cnt1 << endl;
			}
			if (mat1 == n) is1 = 1;
			//cout << cnt1 << endl;
			int sumt = add[mat1][mat1];
			//cout << mat << " 
 			if ( cnt1 + sumt > k) continue;
			
			if ( cnt1 + sumt == k && is1 == 1 ) {
				pre[is1][mat1][inc1][cnt1] = st;
				prech[is1][mat1][inc1][cnt1] = ins;
				//cout << mat1 << " " << inc1 << " " << cnt1 << endl;
				Out( Make_State(is1, mat1, inc1, cnt1) );
				return len + 1;
			}
			if ( dis[is1][mat1][inc1][cnt1] > -1) continue;
			
			dis[is1][mat1][inc1][cnt1] = len + 1;
			pre[is1][mat1][inc1][cnt1] = st;
			prech[is1][mat1][inc1][cnt1] = ins;
			
			Q.push( Make_State(is1, mat1, inc1, cnt1) );
		}
	}
	return 0;
}

int Check(int l, int r, int len) {
	for (int i = l, j = 1; i <= r; ++i, ++j) {
		if (s[i] > s[j]) return -1;
		if (s[i] < s[j]) return 1;
	}
	return 0;
}

void Init() {
	memset( mx, 0, sizeof(mx) );
	memset( sum, 0, sizeof(sum) );
	memset( trans, 0, sizeof(trans) );
	memset( add, 0, sizeof(add) );
	memset( pre, 0, sizeof(pre) );
	memset( prech, 0, sizeof(prech) );
	
	mx[1] = n;
	for (int j = 2; j <= n; ++j) {
		while (s[mx[j] + 1] == s[j + mx[j] + 1 - 1]) ++mx[j];
	}
	
	if (s[1] == '0') {
		trans[0][0] = 1;
	}
	else {
		sum[0][0] = trans[0][1] = 1;
	}
	
	
	
	for (int i = 1; i <= n; ++i) {
		//cout << i << endl;
		for (int ins = 0; ins <= 1; ++ins) {
			//ins ^= 1;
			//cout << i << " " << ins << endl;
			for (int j = 1; j <= i; ++j) {
				//cout << j << endl;
				int lst = i + 1 - j + 1;
				//cout << j << " " << s[lst] << endl;
				if (j + mx[j] - 1 >= i && s[lst] == ins + '0') {
					//cout << j << " " << lst << endl;
					trans[i][ins] = lst;
					break;
				}
				else {
					int t = Check(j, i, lst - 1);
					if (t == 1) ++sum[i][ins];
					else if (t == 0 && j - i + 1 != n) sum[i][ins] += (ins + '0' < s[lst]);
				}
			}
			if (trans[i][ins] == 0) {
				if (ins + '0' == s[1]) trans[i][ins] = 1;
				else {
					trans[i][ins] = 0;
					sum[i][ins] += (ins + '0' < s[1]);
				}
			}
			
			//cout << i << " " << ins << " " << sum[i][ins] << " " << trans[i][ins] << endl;
 		}
	}
	
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= i; ++j) {
			int t = i - j + 1;
			if (t < n) add[j][i] = ( Check(j, i, t) >= 0 );
		}
	}
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) 
			add[i][j] = add[i][j] + add[i - 1][j] + add[i][j - 1] - add[i - 1][j - 1];
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin >> c >> T;
	while (T--) {
		cin >> n >> k;
		memset(s, 0, sizeof(s));
		scanf("%s", s + 1);
		Init();
		int ans = BFS();
		if (ans == 0) printf("Impossible");
		cout << endl;
	}
	return 0;
}
