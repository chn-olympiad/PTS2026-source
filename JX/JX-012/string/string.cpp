#include <bits/stdc++.h>
using namespace std;

#define For(i, a, b) for (auto i = (a); i <= (b); i++)
#define Rof(i, a, b) for (auto i = (a); i >= (b); i--)
#define sr cin
#define sw cout
#define endl '\n'
using i64 = long long;

void mika() {
	int n, k;
	sr >> n >> k;
	string str;
	sr >> str;
	For(i, 1, 15) {
		For(j, 0, (1 << i) - 1) {
			bool f = false;
			int g = 0;
			int x = j;
			string tmp;
			For(k, 1, i) {
				tmp.push_back(x % 2 + '0');
				x /= 2;
			}
			For(l, 1, i) {
				string d;
				For(r, l, i) {
					d.push_back(tmp[r - 1]);
					if (d < str) {
						g++;
					}
					if (d == str) {
						f = true;
					}
				}
			}
			if (g == k && f) {
				sw << tmp << endl;
				return;
			}
		}
	}
	sw << "Impossible" << endl;
}

int main(int argc, char const* argv[]) {
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	sr >> c >> T;
	while (T--) mika();
	return 0;
}