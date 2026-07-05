#include "perm.h"
#include <vector>
#include <memory.h>

int cc;
int nn;
std::vector<int> ans;
int q[13][13];
int pos[13];

bool dfs(const int i)
{
	if (i >= 0) {
		for (int l = i, x = 0; l >= 0; --l) {
			while (pos[x] >= l)
				++x;
			if (x != q[l][i])
				return false;
		}
	}
	if (i == nn - 1)
		return true;
	for (int j = 0; j < nn; ++j) {
		if (pos[j] != -1)
			continue;
		ans[i + 1] = j;
		pos[j] = i + 1;
		if (dfs(i + 1))
			return true;
		pos[j] = -1;
	}
	return false;
}

void init(int c, int t)
{
	cc = c;
}

std::vector<int> perm(int n)
{
	nn = n;
	ans.resize(n);
	if (cc <= 3) {
		for (int l = 0; l < n; ++l)
			for (int r = l; r < n; ++r)
				q[l][r] = query(l, r);
		memset(pos, -1, (n + 1) * sizeof(int));
		dfs(-1);
		return ans;
	} else if (9 <= cc && cc <= 10) {
		int x = 1;
		ans[0] = 0;
		for (int i = 1; i < n; ++i)
			ans[i] = -1;
		for (int i = 1, j = 1; i < n && x < n; ++i) {
			const int q = query(0, i);
			if (q == x)
				continue;
			ans[i] = x;
			for (int k = x + 1; k < q; ++k) {
				while (ans[j] != -1)
					++j;
				ans[j] = k;
			}
			x = q;
		}
//		for (int i = 0; i < n; ++i)
//			std::cerr << ans[i] << ' ';
//		std::cerr << '\n';
		return ans;
	} else if (11 <= cc && cc <= 12) {
		int l = 0;
		int r = n - 1;
		while (l < r) {
			const int mid = (l + r) / 2;
			if (query(l, mid) > 0)
				r = mid;
			else
				l = mid + 1;
		}
		ans[l] = 0;
		for (int i = l + 1; i < n; ++i)
			ans[i] = query(0, i - 1);
		for (int i = 0; i < l; ++i)
			ans[i] = query(i + 1, n - 1);
		return ans;
	} else {
		int l = 0;
	int r = n - 1;
	while (l < r) {
		const int mid = (l + r) / 2;
		if (query(l, mid) > 0)
			r = mid;
		else
			l = mid + 1;
	}
	int zero = l;
	int ll = zero;
	int rr = zero;
	auto f = [&](){
		while (ll >= l) {
			if (ans[ll] == -1)
				return ll;
			--ll;
		}
		while (rr <= r) {
			if (ans[rr] == -1)
				return rr;
			++rr;

		}
	};
	for (int i = 0; i < n; ++i)
		ans[i] = -1;
	ans[l] = 0;
	for (int x = 1; x < n; ) {
		int q;
		if (query(0, r) > x) {
			while (l > 0) {
				--l;
				q = query(l, r);
				if (q != x)
					break;
			}
			ans[l] = x;
		} else {
			while (r < n - 1) {
				++r;
				q = query(l, r);
				if (q != x)
					break;
			}
			ans[r] = x;
		}
		for (int k = x + 1; k < q; ++k) {
			const int p = f();
			ans[p] = k;
		}
		x = q;
	}
}

}
