// i love ccf
// luogu uid: 995283
// buhui T1 meiyouxiwangle

#include<bits/stdc++.h>

#define int long long

using namespace std;

const int mod = 998244353;

int inv[5005];
vector<int> to[5005];
int len[5005], sz[5005];
int dp[5005][5005];
int pre[5005][5005], suf[5005][5005];
int tmp[5005];
int pr[5005], sf[5005];
int ans;

void dfs(int x, int fa) {
	len[x] = sz[x] = 1;
	for (int v: to[x])
		if (v != fa) {
			dfs(v, x);
			len[x] = max(len[x], len[v] + 1);
			sz[x] += sz[v];
		}
}

void dft(int x, int fa) {
	sort(to[x].begin(), to[x].end(), [](int joe, int zxq) -> bool {
		return len[joe] < len[zxq];
	});
	if (x != 1) to[x].pop_back(); // pop father
	for (int v: to[x]) if (v != fa) dft(v, x);
	if (!to[x].size()) dp[x][1] = 1;
	pre[0][0] = suf[to[x].size() + 1][0] = 1;
	for (int i = 1; i <= to[x].size(); i++) {
		int v = to[x][i - 1]; 
		for (int j = 0; j <= pr[i - 1]; j++)
			for (int k = 0; k <= len[v]; k++)
				(pre[i][j + k] += pre[i - 1][j] * dp[v][k]) %= mod;
		pr[i] = pr[i - 1] + len[v];
	}
	for (int i = to[x].size(); i >= 1; i--) {
		int v = to[x][i - 1];
		for (int j = 0; j <= sf[i + 1]; j++)
			for (int k = 0; k <= len[v]; k++)
				(suf[i][j + k] += suf[i + 1][j] * dp[v][k]) %= mod;
		sf[i] = sf[i + 1] + len[v];
	}
	for (int i = 1; i <= to[x].size(); i++) {
		int v = to[x][i - 1];
		for (int j = 0; j <= pr[i - 1]; j++)
			for (int k = 0; k <= sf[i + 1]; k++)
				(tmp[j + k] += pre[i - 1][j] * suf[i + 1][k]) %= mod; // it will tle
		int sm = 0;
		for (int j = 0; j <= len[v]; j++)
			for (int k = 0; k <= pr[i - 1] + sf[i + 1]; k++) {
				int t = dp[v][j] * j % mod * inv[j + k] % mod * tmp[k] % mod;
				(dp[x][j + 1] += t) %= mod;
				(sm += t) %= mod;
			}
		(ans += (mod + 1 - sm) * sz[v]) %= mod;
		fill(tmp, tmp + pr[i - 1] + sf[i + 1] + 1, 0);
	}
	for (int i = 0; i <= to[x].size() + 1; i++) {
		fill(pre[i], pre[i] + pr[i] + 1, 0);
		fill(suf[i], suf[i] + sf[i] + 1, 0);
		pr[i] = sf[i] = 0;
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	inv[1] = 1;
	for (int i = 2; i <= 5000; i++) inv[i] = inv[mod % i] * (mod - mod / i) % mod;
	int c, t;
	cin >> c >> t;
	while (t--) {
		int n;
		cin >> n;
		for (int i = 1; i <= n; i++) to[i].clear();
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			to[u].push_back(v);
			to[v].push_back(u);
		}
		ans = 0;
		memset(dp, 0, sizeof(dp));
		dfs(1, 0), dft(1, 0);
		cout << ans << endl;
	}
	return 0;
}

/*
341799

pantutewudajunfa
fandangfenziyexinjia
zouzipaitouxiangpai
xiuzhengzhuyidaeba
heixianrenwubugeming
heixiucaiheishouheibangxiong
jingyanzhuyimingzhupai
zhongyongzhidaobianselong
banjiaoshiqiangtoucao
laohaorenxiaoxiumiao
zaoyaogongsichuanhuatong
niliuxiefengxiaopachong

55 days at peking (english lyrics)
the year was 1900
t'is worth remembering
the men who lived through
55 days at peking
t'was called the boxer insurrection
a bloody oriental war
against all nations
of the diplomatic corps
the flags of france and britain
how they fluttered in the breeze
the italian and the russian
and the flag of the japanese
then came the sound of bugles
the rolling drums of doom
and the streets of the peking
were empty as a tomb
the empress of all china
give the signal to begin
let the foreign devils
be driven from peking
they stormed the french legation
the attacked with shot and shell
and they came in blood red blouses
screaming sha shou as they fell
the drums have long been muffled
the bugles cease to ring
but through the ages
you can hear them echoing
bom bom bom bom bom bom
bom bom bom bom bom bom
bom bom bom bom bom bom
55 days at peking
bom bom bom bom bom bom
bom bom bom bom bom bom
bom bom bom bom bom bom
55 days at peking
*/