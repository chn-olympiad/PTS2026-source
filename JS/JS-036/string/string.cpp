// i love ccf
// luogu uid: 995283
// 1~9 45pts

#include<bits/stdc++.h>

using namespace std;

int dp[2005];

int calc0(int i, int n) {
	return i * (i + 1) / 2 - (i >= n ? (i - n + 1) * (i - n + 2) / 2 : 0);
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c, t;
	cin >> c >> t;
	while (t--) {
		int n, k;
		string s;
		cin >> n >> k >> s;
		bool f0 = 0, f1 = 0;
		for (char c: s) {
			f0 |= (c == '0');
			f1 |= (c == '1');
		}
		int ans = -1, x = 0;
		for (int i = 0; i < n; i++) (x *= 2) += s[i] - 48;
		for (int i = n; i <= 15; i++) {
			for (int j = 0; j < (1 << i); j++) {
				bool ok = false;
				for (int l = 0; l + n <= i and !ok; l++)
					ok |= (x == ((j >> l) & ((1 << n) - 1)));
				if (!ok) continue;
				int cnt = 0;
				for (int l = 0; l < i; l++) {
					string t;
					for (int p = l; ~p; p--) {
						t += 48 + ((j >> p) & 1);
						if (t < s) cnt++;
						else break;
					}
				}
				if (cnt == k) {
					ans = j;
					break;
				}
			}
			if (~ans) {
				for (int l = i - 1; ~l; l--) cout << ((ans >> l) & 1);
				cout << endl;
				break;
			}
		}
		if (ans == -1) {
			if (!f1) {
				if (n == 1 or k < n * (n + 1) / 2 - 1) cout << "Impossible" << endl;
				else {
					// fake greedy
					memset(dp, 0x3f, sizeof(dp));
					dp[0] = 0;
					for (int i = 1; i <= k; i++)
						for (int j = 1; calc0(j, n) <= i; j++)
							dp[i] = min(dp[i], dp[i - calc0(j, n)] + j + 1);
					int mn = 1e9;
					for (int i = n; calc0(i, n) <= k; i++) mn = min(mn, dp[k - calc0(i, n)] + i + 1);
					int ppp = 0;
					for (int i = n; calc0(i, n) <= k; i++)
						if (mn == dp[k - calc0(i, n)] + i + 1) ppp = i;
					k -= calc0(ppp, n);
					for (int j = 0; j < ppp; j++) cout << 0;
					while (k) {
						for (int j = 1; calc0(j, n) <= k; j++)
							if (dp[k] == dp[k - calc0(j, n)] + j + 1) ppp = j;
						cout << 1;
						k -= calc0(ppp, n);
						for (int i = 0; i < ppp; i++) cout << 0;
					}
					cout << endl;
				}
			} else cout << "Impossible" << endl;
		}
	}
}

/*
40+30=70 -> gunmu
misikamosikawoshimoka

mantis shishenmeyisia? mangshe!
zyltql ymhtql lzqtql mytql
wzytql whctql fjbtql hxytql
wtcl

yeshilaliangfeifan

麟林
zhuxinqiao
yizhengrenzhiyan
benfutuiduanniyizhiyilai
cuoheliangjiaxiaoernvshujia
zhizaojiaohanliangjiachouhenshizhen
zhuxinqiaonizhegerenmianshouxindechusheng
wangfeiworucihoudaini
tangxiatingpan
zhuxinqiao
nixianhoujianshayaneryuyujuan
gengsitongliaoguotumoupanbian
suozuosuoweifalinanrong
zuiwukeshe
benfuyidasonglvli
pannizhadaozhixing
lairenna
hutouzhacihou
kai~~~zha~~~
zha!

zgxeslnszqyht
fqmywswtzbj
twydjhgzyzjfl
sxfcytxsbdc
fssfblknzzfzy
shbjxyqlgdzsx
dztxkygbdcmhcb
pxrzydmyrysp
cxthflyhtxqj
ybygzqdgcbj
bfyyxqpdgzbfn
dfgxdhymdexxr
ctdbxgkhhhlc
ygzjmwdqytjs
zkhndsmscjwmxr
rxyftwswtzbj
fqmywswtzbj
*/