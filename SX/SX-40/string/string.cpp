#include<bits/stdc++.h>

using namespace std;

int C;

void _main();

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int t; scanf("%d%d", &C, &t);
	while(t --) _main();
	return 0;
}

int n, k;
int s[2211], f[2202][2202]；
int v[2222], w[2222], dp[2202];
pair<int, int> to[2202][2202];
string str;

void write(int i, int j){
	if(j == 0) return ;
	int k = to[i][j].second;
	putchar('1');
	for(int i = 1; i < k; i ++) putchar('0');
	write(to[i][j].first, j - k * (k - 1) / 2);
}

void _main(){
	scanf("%d%d", &n, &k);
	str = "";
	for(int i = 1; i <= n; i ++) scanf("%1d", &s[i]), str += (s[i] + '0');
	if(n == 1 && s[1] == 0) return puts("Impossible"), void();
	if(C <= 3){
		for(int i = n; i <= 15; i ++){
			for(int t = 0; t < (1 << i); t ++){
				bool fl = 0;
				for(int j = 1; j <= i; j ++){
					if(((t >> (j - 1)) & 1) == s[1] && j + n - 1 <= i){
						int f = 1;
						for(int k = j + 1, l = 2; f && l <= n; l ++, k ++){
							if(((t >> (k - 1)) & 1) != s[l]) f = 0;
						}
						if(!f) continue;
						fl = 1;
					}
				}
				if(!fl) continue;
				string st = "";
				for(int j = 1; j <= i; j ++) st += ((t >> (j - 1)) & 1) + '0';
				int cnt = 0;
				for(int j = 1; j <= i; j ++){
					for(int l = 1; l <= i - j + 1; l ++){
						if(st.substr(j - 1, l) < str) cnt ++;
						else break;
						if(cnt > k) break;
					}
					if(cnt > k) break;
				}
				if(cnt == k){
					cout<<st<<'\n';
					return ;
				}
			}
		}
		puts("Impossible");
	} else if(C <= 6){
		int nw = n * (n + 1) / 2 - 1;
		if(nw > k) return puts("Impossible"), void();
		int m = 0;
		for(int i = 1; i * (i + 1) / 2 <= k - nw; i ++){
			if(i < n){
				v[++ m] = i * (i + 1) / 2;
			} else {
				v[++ m] = n * (n - 1) / 2 + (i - n + 1) * (n - 1);
			}
			w[m] = i + 1;
		}
		memset(f, 0x3f, sizeof f);
		f[0][0] = 0;
		for(int i = 1; i <= m; i ++){
			for(int j = 0; j <= k - nw; j ++){
				f[i][j] = f[i - 1][j]; to[i][j] = to[i - 1][j];
				if(j < v[i]) continue;
				if(f[i][j - v[i]] + w[i] < f[i][j]){
					f[i][j] = f[i][j - v[i]] + w[i];
					to[i][j] = {i, w[i]};
				}
				if(f[i - 1][j - v[i]] + w[i] < f[i][j]){
					f[i][j] = f[i - 1][j - v[i]] + w[i];
					to[i][j] = {i - 1, w[i]};
				}
			}
		}
		int ans = nw + f[m][k - nw];
		int nnw = nw;
		for(int i = 1; ; i ++){
			nw += n - 1;
			if(nw > k) break;
			ans = min(ans, n + i + f[m][k - nw]);
		}
		if(ans > (1 << 30)) return puts("Impossible"), void();
		cerr<<ans<<'\n';
		if(ans == nnw + f[m][k - nw]) return cout<<str<<'\n', void();
		for(int i = 1; ; i ++){
			nnw += n - 1;
			str += '0';
			if(nnw > k) break;
			if(n + i + f[m][k - nnw] == ans) return cout<<str, write(m, k - nnw), cout<<'\n', void();
		}
		puts("Impossible");
	} else {
		//shi'jian'bu'gou'da'bao'li'le,jiu'zhe'yang'AFO'ba,"kfccfc"
		for(int i = n; i <= 200; i ++){
			for(int t = 0; t < (1 << i); t ++){
				bool fl = 0;
				for(int j = 1; j <= i; j ++){
					if(((t >> (j - 1)) & 1) == s[1] && j + n - 1 <= i){
						int f = 1;
						for(int k = j + 1, l = 2; f && l <= n; l ++, k ++){
							if(((t >> (k - 1)) & 1) != s[l]) f = 0;
						}
						if(!f) continue;
						fl = 1;
					}
				}
				if(!fl) continue;
				string st = "";
				for(int j = 1; j <= i; j ++) st += ((t >> (j - 1)) & 1) + '0';
				int cnt = 0;
				for(int j = 1; j <= i; j ++){
					for(int l = 1; l <= i - j + 1; l ++){
						if(st.substr(j - 1, l) < str) cnt ++;
						else break;
						if(cnt > k) break;
					}
					if(cnt > k) break;
				}
				if(cnt == k){
					cout<<st<<'\n';
					return ;
				}
			}
		}
		puts("Impossible");
	}
	return ;
}