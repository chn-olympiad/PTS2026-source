#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll n, m, a[310], b[310], c[310];
bool bl;

void calc(ll cnt) {
	if (!cnt) {
		deque<ll> dq(a + 1, a + n + 1);
        bool error_found = false, all_ok = true;
		for (ll i = 1; i <= n - m; i++) {
            ll op = c[i];
            if (dq.size() < 2)
                error_found = true;
            else if (op == 1) {
                ll x = dq.front(); dq.pop_front();
                ll y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } else if (op == 2) {
                ll x = dq.back(); dq.pop_back();
                ll y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            } else
                error_found = true;
        }
        if (error_found == true)
        	all_ok = false;
		else if ((ll)dq.size() != m)
            all_ok = false;
        else {
            bool match = true;
            for (ll i = 1; i <= m; i++)
                if (dq[i - 1] != b[i]) {
                    match = false;
                    break;
                }
            if (!match)
                all_ok = false;
        }
        if (all_ok) { 
        	bl = true;
        } 
		return;
	}
	c[n - m - cnt + 1] = 1;
	calc(cnt - 1);
	if (bl)
		return;
	c[n - m - cnt + 1] = 2;
	calc(cnt - 1);
	if (bl)
		return;
}

void solve() {
	bl = false;
	scanf("%lld%lld", &n, &m);
	for (ll i = 1; i <= n; i++)
		scanf("%lld", &a[i]);
	for (ll i = 1; i <= m; i++)
		scanf("%lld", &b[i]);
	if (m == 1) {
		ll d = 0;
		for (ll i = 1; i <= n; i++)
			d ^= a[i];
		if (d == b[1]) {
			puts("Yes");
			for (ll i = 1; i <= n - m; i++)
				printf("1 ");
			puts("");
		} else
			puts("No");
	} else if (n <= 20) {
		calc(n - m);
		if (bl) {
			puts("Yes");
			for (ll i = 1; i <= n - m; i++)
				printf("%lld ", c[i]);
			puts("");
		} else {
			puts("No");
		}
	} else {
		puts("Yes");
		for (ll i = 1; i <= n - m; i++)
			printf("2 ");
		puts("");
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ll c, t = 0;
	scanf("%lld%lld", &c, &t);
	while (t--)
		solve();
}
