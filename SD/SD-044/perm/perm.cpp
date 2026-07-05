#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)

template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b, 0); }
template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b, 0); }

typedef unsigned int us;
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef vector <int> vi;
typedef vector <pii> vpi;

const int N = 30005;

int val1[N], val2[N], chk[N];

void init(int, int) {  }
vi perm(int n) {
	val1[n - 1] = val2[0] = n;
	int pos = 0;
	per(i, n - 2, 0) {
		val1[i] = query(0, i);
		if (!val1[i]) {
			pos = i + 1;
			break;
		} 
	}
	per(i, pos, 1) val2[i] = query(i, n - 1);
	memset(chk, 0, sizeof(chk));
	vi ans(n, -1);
	ans[pos] = 0;
	chk[0] = 1;
	int lst = pos;
	vpi tian;
	rep(i, pos + 1, n - 1) {
		if (val1[i] != val1[i - 1]) {
			ans[i] = val1[i - 1], chk[val1[i - 1]] = 1;
			rep(j, lst + 1, i - 1) tian.push_back({val1[i - 1], j});
			lst = i;
		}
	}
	lst = pos;
	per(i, pos - 1, 0) {
		if (val2[i] != val2[i + 1]) {
			ans[i] = val2[i + 1], chk[val2[i + 1]] = 1;
			per(j, lst - 1, i + 1) tian.push_back({val2[i + 1], j});
			lst = i;
		}
	}
	sort(tian.begin(), tian.end());
	int p = 0;
	for (auto nd : tian) {
		while (chk[p]) p++;
		ans[nd.second] = p, chk[p] = 1; 
	}
	return ans;
}
