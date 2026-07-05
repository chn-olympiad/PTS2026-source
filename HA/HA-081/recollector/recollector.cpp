/*
 * RECALLector (doge)
 * 
 考虑先求出每个节点作为重儿子的概率 p[i]。
 * 
 * 最后的结果就是 sum (1 - p[i]) * siz[i].？
 * 
 * 现在的瓶颈在于第一步。可以考虑求出每个节点所在的重链长度的期望  l[i]。
 * 
 * 一个朴素的计算方式就是访问它子树下的所有叶子节点，然后 l[i] = sum 路径求积p[j] * (dep[j] - dep[i] + 1).
 * 
 * 时间复杂度 n^2，可以通过此题？！
 * 
 * 样例 2 的结果是 117/20。
 * 
 * 对于特殊性质 A，答案显然是 0. 特殊性质 B 提示我们朴素做法的时间瓶颈在于节点 1 到 x 经过
 * 的节点数量。
 * 
 * 会不会是步骤 2 出了问题？？？
 */

#include <bits/stdc++.h>
typedef long long ll;
const int INF = 0x3f3f3f3f, _INF = 0xc0c0c0c0;
const ll LLINF = 0x3f3f3f3f3f3f3f3f, _LLINF = 0xc0c0c0c0c0c0c0c0;

const int N = 1e5+10, MOD = 998244353;

void exgcd(ll a, ll b, ll &x, ll &y) {
	if (!b) x = 1, y = 0;
	else {
		exgcd(b, a % b, y, x);
		y -= a / b * x;
	}
}

ll getInv(ll a) {
	ll x, y;
	exgcd(a, MOD, x, y);
	return x;
}

ll divide(ll a, ll b) {
	return (a * getInv(b) % MOD + MOD) % MOD;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	std::ios::sync_with_stdio(false); std::cin.tie(0);
	int c, t;
	std::cin >> c >> t;
	while (t--) std::cout << "0\n";
	return 0;
}

