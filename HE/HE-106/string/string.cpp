#include <bits/stdc++.h>
using namespace std;
int c,T;
struct ss {
	int h,len;
	ss() {h = len = 0;}
	void pback(int c) {h = h<<1|c; len++;}
	bool operator<(ss b) const {
		int x = h,y = b.h;
		if(len<b.len) x <<= (b.len-len);
		else y <<= (len-b.len);
		return (x==y)?(len<b.len):(x<y);
	}
	bool operator==(ss b) {return h==b.h&&len==b.len;}
};
int n,k,f[2005],dp[2005][2],pp[2005][2],pc[2005][2]; string s;
void solve() {
	cin >> n >> k >> s; ss T;
	bool all0 = true;
	for(int i = 0; i < n; i++) all0 &= (s[i]=='0');
	if(all0) {
		for(int i = 0; i <= k+3; i++) {
			f[i] = 0; dp[i][0] = dp[i][1] = 0x3f3f3f3f; pp[i][0] = pp[i][1] = pc[i][0] = pc[i][1] = 0;
		}
		for(int i = 0; i <= k+3; i++) {
			for(int j = 1; j < n && j <= i; j++) f[i] += (i-j+1);
			if(f[i] > k) break;
		}
		dp[0][0] = 0;
		for(int i = 0; i <= k+3; i++) {
			if(!f[i]) continue;
			for(int j = 0; j+f[i] <= k+3; j++) {
				if(i < n) {
					int &x = dp[j+f[i]][0];
					if(x > dp[j][0]+i+1) x = dp[j][0]+i+1,pp[j+f[i]][0] = i;
				} else {
					int &x = dp[j+f[i]][1];
					if(x > dp[j][0]+i+1) x = dp[j][0]+i+1,pp[j+f[i]][1] = i,pc[j+f[i]][1] = 0;
					if(x > dp[j][1]+i+1) x = dp[j][1]+i+1,pp[j+f[i]][1] = i,pc[j+f[i]][1] = 1;
				}
			}
		}
		//cerr << dp[k][1] << ' ' << dp[11][1] << endl;
		if(dp[k][1] == 0x3f3f3f3f) {puts("Impossible"); return ;}
		int x = k,c = 1; while(x) {
			//if(!pp[x][c]) cerr << x << ' ' << c << endl;
			for(int i = 1; i <= pp[x][c]; i++) putchar('0');
			int tx = x-f[pp[x][c]],tc = pc[x][c];
			if(tx) putchar('1'); x = tx,c = tc;
		} puts("");
		return ;
	}
	for(int i = 0; i < n; i++) T.pback(s[i]-'0');
	bool ok = false;
	for(int len = n; len <= 15; len++) {
		for(int msk = 0; msk < (1<<len); msk++) {
			int g = 0,h = 0;
			for(int l = 1; l <= len; l++) {
				ss t; for(int r = l; r <= len; r++) {
					t.pback(msk>>(r-1)&1);
					if(T == t) g = 1; if(t < T) h++;
				}
			}
			if(g && h == k) {
				for(int i = 1; i <= len; i++) putchar('0'+(msk>>(i-1)&1)); puts("");
				ok = true; break;
			}
		} if(ok) break;
	}
	if(!ok) puts("Impossible");
}
int main() {
	freopen("string.in","r",stdin); freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(false);
	cin >> c >> T; while(T--) solve();
	return 0;
}
