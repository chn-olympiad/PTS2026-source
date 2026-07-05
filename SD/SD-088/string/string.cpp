#include<bits/stdc++.h>
//#define int long long
#define ll long long
#define PII pair<int, int>
#define Kg putchar(' ')
#define Ed putchar('\n')
bool __begin__;
using namespace std;
const ll N = 210, inf = 1e9, INF = 1e18;
template<class T> inline void read(T &x){x = 0;int f = 1;char ch = getchar();for(; ch < '0' || ch > '9'; ch = getchar()){if(ch == '-'){f = -1;}}for(; ch >= '0' && ch <= '9'; ch = getchar()){x = (x << 3) + (x << 1) + (ch ^ 48);}x *= f;}
template<class T> inline void print(T x){if(x < 0){putchar('-'), print(-x);}else if(x < 10){putchar(x ^ 48);}else{print(x / 10), putchar(x % 10 + '0');}}
int c, T;
int n, K;
char s[N], t[N];
int sum[N];
map<pair<PII, PII>, bool>bj, sc;
map<pair<PII, PII>, int>dp;
map<pair<PII, PII>, pair<PII, PII>>sx;
//int dp[100][100][100][2];
//int lst[100][100][100][2];
//int X[100][100][100][2];
//int Y[100][100][100][2];
//int Z[100][100][100][2];
//int nm[100][100][100][2];
//int lai, wan, tai;
queue<pair<PII, PII>>q;
int ans;
int nxt[N];
int kfc[N];
int ksu[N];
int x, y, z;
pair<PII, PII>I, J, iJJKs;
bool __end__;
signed main(){
//	printf("%lldMB\n", (&__begin__ - &__end__) >> 20);
//	freopen("string1.in", "r", stdin);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	read(c), read(T);
	while(T--){
		for(int i = 1; i <= n; i++) nxt[i] = kfc[i] = 0;
		bj.clear();
		dp.clear();
		sx.clear();
		sc.clear();
		ans = inf;
		while(!q.empty()) q.pop();
		read(n), read(K);
		scanf("%s", s + 1);
		if(c <= 3){
//			print(n), Ed;
			int fl = 1;
			for(int len = 1; len <= 15; len++){
				for(int I = 0; I < 1 << len; I++){
					int ffl = 0, su = 0;
					for(int i = 1; i <= len; i++){
						for(int j = 1; j <= n && i + j - 1 <= len; j++){
							if((I >> (i + j - 1 - 1) & 1) != s[j] - '0'){
								if((I >> (i + j - 1 - 1) & 1) < s[j] - '0'){
									su += (len - (i + j - 1) + 1);
								}
								break;
							}
							if(j == n) ffl = 1;
							else su++;
						}
					}
					if(ffl && su == K){
						fl = 0;
						for(int i = 1; i <= len; i++){
							print(I >> (i - 1) & 1);
						}Ed;
						break;
					}
				}
				if(!fl) break;
			}
			if(fl) puts("Impossible");
			continue;
		}
		sum[1] = 1;
		for(int i = 2; i <= n; i++){
			int j = nxt[i - 1];
			while(s[i] != s[j + 1] && j) j = nxt[j];
			if(s[i] == s[j + 1]) nxt[i] = j + 1;
			j = nxt[i - 1];
			while(s[i] == s[j + 1] && j) j = nxt[j];
			if(s[i] != s[j + 1]) kfc[i] = j + 1;
			sum[i] = 1, j = nxt[i];
			while(j){
				sum[i]++;
				j = nxt[j];
			}
		}sum[n]--;
//		for(int i = 1; i <= n; i++) print(sum[i]), Kg;
//		Ed;
//		for(int i = 0; i <= n; i++){
//			for(int j = 0; j <= K; j++){
//				for(int k = 0; k <= K; k++){
//					dp[i][j][k] = inf;
//				}
//			}
//		}
		I = {{0, 0}, {0, 0}};
		bj[I] = 1;
		q.push(I);
		dp[I] = 0;
		while(!q.empty()){
			I = q.front();
			int i = q.front().first.first, j = q.front().first.second, k = q.front().second.first;
			int fl = q.front().second.second;
//			print(i), Kg, print(j), Kg, print(k), Kg, print(fl), Kg, print(dp[I]), Ed;
//			J = I;
//			int cnt = 0;
//			while(J != pair<PII, PII>{{0, 0}, {0, 0}}){
//				t[++cnt] = sc[J] + '0';
//				J = sx[J];
//			}
//			for(int i = cnt; i; i--){
//				putchar(t[i]);
//			}Ed;
			q.pop();
			if(j == K && fl){
				ans = min(ans, dp[I]);
				iJJKs = I;
//				if(ans == dp[I]){
//					lai = i, wan = j, tai = k;
//				}
				continue;
			}
			if(j > K) break;
			if(i + 1 == n) J = {{i + 1, j + k + sum[i + 1] + (s[i + 1] == '0' ? sum[kfc[i + 1]] : 0)}, {k + (s[i + 1] == '0' ? sum[kfc[i + 1]] : 0), 1}};
			else if(i == n) J = {{nxt[n] + 1, j + sum[nxt[n] + 1] + k + (s[nxt[n] + 1] == '0' ? sum[kfc[nxt[n] + 1]] : 0)}, {k + (s[nxt[n] + 1] == '0' ? sum[kfc[nxt[n] + 1]] : 0), fl}};
			else J = {{i + 1, j + sum[i + 1] + k + (s[i + 1] == '0' ? sum[kfc[i + 1]] : 0)}, {k + (s[i + 1] == '0' ? sum[kfc[i + 1]] : 0), fl}};
//			if(I == pair<PII, PII>{{2, 8}, {2, 0}}){
//				print(J.first.first), Kg, print(J.first.second), Kg, print(J.second.first), Kg, print(J.second.second), Ed;
//			}
			if(!bj[J] || dp[J] > dp[I] + 1){
				bj[J] = 1;
				q.push(J);
				dp[J] = dp[I] + 1;
				sc[J] = s[J.first.first] - '0';
				sx[J] = I;
			}
			if(i == n){
				if(s[nxt[n] + 1] == '0'){
					J = {{kfc[nxt[n] + 1], j + k}, {k, fl}};
					if(!bj[J] || dp[J] > dp[I] + 1){
						bj[J] = 1;
						q.push(J);
						dp[J] = dp[I] + 1;
						sc[J] = s[J.first.first];
						sx[J] = I;
					}
				}
				else{
//					puts("ALIFV");
					J = {{kfc[nxt[n] + 1], j + k + sum[nxt[n]] + (s[1] == '1')}, {k + sum[nxt[n]] + (s[1] == '1'), fl}};
//					print(J.first.second), Ed;
					if(!bj[J] || dp[J] > dp[I] + 1){
						bj[J] = 0;
						q.push(J);
						dp[J] = dp[I] + 1;
						sc[J] = s[J.first.first];
						sx[J] = I;
					}
				}
			}
			else{
				if(s[i + 1] == '0'){
					J = {{kfc[i + 1], j + k}, {k, fl}};
					if(!bj[J] || dp[J] > dp[I] + 1){
						bj[J] = 1;
						q.push(J);
						dp[J] = dp[I] + 1;
						sc[J] = s[J.first.first];
						sx[J] = I;
					}
				}
				else{
					J = {{kfc[i + 1], j + k + sum[i] + (s[1] == '1')}, {k + sum[i] + (s[1] == '1'), fl}};
					if(!bj[J] || dp[J] > dp[I] + 1){
						bj[J] = 0;
						q.push(J);
						dp[J] = dp[I] + 1;
						sc[J] = s[J.first.first];
						sx[J] = I;
					}
				}
			}
		}
		if(ans == inf) puts("Impossible");
		else{
//			print(ans), Ed;
			int cnt = 0;
			while(iJJKs != pair<PII, PII>{{0, 0}, {0, 0}}){
				s[++cnt] = sc[iJJKs] + '0';
				iJJKs = sx[iJJKs];
			}
			for(int i = cnt; i; i--){
				putchar(s[i]);
			}Ed;
//			while(lai || wan || tai){
//				print(lst[lai][wan][tai]);
//				x = X[lai][wan][tai];
//				y = Y[lai][wan][tai];
//				z = Z[lai][wan][tai];
//				lai = x, wan = y, tai = z;
//			}
//			Ed;
		}
	}
	return 0;
}

