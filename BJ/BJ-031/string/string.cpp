#include<bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int c, t, n, k;
int a[20], b[20], f[2005], lst[2005], ans[100005];
int g[4005][4005], len[4005][4005];
string s;

int calc(int w){
	if (w < n) return w*(w+1)/2;
	if (w == n) return w*(w+1)/2-1;
	return (n-1)*w-(n-1)*(n-2)/2;
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while (t--){
		cin >> n >> k >> s;
		if (c <= 3){
			for (int i=0; i<n; i++) a[i] = (s[i]-'0');
			for (int i=n; i<=15; i++){
				for (int S=0; S<(1<<i); S++){
					for (int j=0; j<i; j++) b[j] = ((S>>j)&1);
					int f = 0;
					for (int l=0; l<i-n+1; l++){
						int flg = 1;
						for (int r=l; r<=l+n-1; r++) flg &= (b[r] == a[r-l]);
						if (flg == 1){ f = 1; break; } 
					}
					if (f == 0) continue;
					int s = 0;
					for (int l=0; l<i; l++){
						for (int r=l; r<i; r++){
							if (b[r] < a[r-l]){ s += (i-1)-r+1; break; }
							if (b[r] > a[r-l]) break;
							if (r-l+1 >= n) break; s++;
						}
					}
					if (s == k){
						for (int j=0; j<i; j++) cout << b[j]; 
						cout << "\n";
						goto ED;
					}
				}
			}
			cout << "Impossible\n"; ED:;
			continue;
		}
		if (c <= 6){
			for (int i=0; i<=k; i++) f[i] = INF, lst[i] = 0;
			f[0] = 0;
			int u = 1;
			while (calc(u+1) <= k) u++;
			for (int i=1; i<=k; i++){
				int mn = INF, p = 0;
				for (int j=1; j<=u; j++){
					int w = calc(j);
					if (w > i) break;
					if (w == i){
						if (mn < j) continue;
						mn = j; p = j;
						continue; 
					}
					int r = j+1+f[i-w];
					if (mn < r) continue;
					mn = r; p = j;
				}
				if (mn == INF){ f[i] = INF; lst[i] = 0; continue; }
				f[i] = mn; lst[i] = p;
			}
			int mn = INF, p = 0;
			for (int i=n; i<=u; i++){
				int w = calc(i);
				if (w > k) break;
				if (w == k){
					if (mn < i) continue;
					mn = i; p = i;
					continue;
				} 
				int r = i+1+f[k-w];
				if (mn < r) continue;
				mn = r; p = i;
			}
			if (mn == INF){ cout << "Impossible\n"; continue; }
			int c = k, cnt = 0;
			while (true){
				int w = calc(p);
				c -= w;
				for (int i=1; i<=p; i++) cnt++, ans[cnt] = 0;
				if (c == 0) break;
				cnt++, ans[cnt] = 1;
				p = lst[c];
			}
			for (int i=1; i<=cnt; i++) cout << ans[i];
			cout << "\n";
			continue;
		}
		if (c <= 9){
			for (int i=0; i<=(k<<1); i++) for (int j=0; j<=k; j++) g[i][j] = 0;
			for (int i=n; i<=k; i++){
				for (int j=0; j*(j+1)/2<=k; j++){
					int l = i+j;
					int w = j*(j+1)/2 + (n-1)*(i-n+1) + (l-(i-n+2)+1+l-i+1)*(n-1)/2;
					if (w > k) continue;
					g[l][w] = 1;
					len[l][w] = i;
				}
			}
			int mn = INF, x = 0, y = 0, ww = 0;
			for (int i=0; i*(i+1)/2<=k; i++){
				for (int l=n; l<=(k<<1); l++){
					int l_ = i+l;
					int w = (l_+l_-i+1)*i/2;
					if (w > k) continue;
					if (g[l][k-w] == 0) continue;
					if (i+l >= mn) continue;
					mn = i+l, x = i, y = l, ww = w;
				}
			}
			if (mn == INF){ cout << "Impossible\n"; continue; }
			for (int p=1; p<=x; p++) cout << "0";
			for (int p=1; p<=len[y][k-ww]; p++) cout << "1";
			for (int p=1; p<=y-len[y][k-ww]; p++) cout << "0";
			cout << "\n";
			continue;
		}
	}
	return 0;
}