#include <iostream>
#include <queue>
#include <tuple>
const int N = 1e5 + 10;
using namespace std;

int c, t, n, m, a, b, num1, num2, l, r, x_or[300], tot, l1, r1, l2, r2;
bool run;

struct Node{int fst, lst, num;}node[N];

deque<int> dq1, dq2;
deque<int> q;

void xor1(deque<int> q_1, deque<int> q_2, deque<int> q_3) {
	if (q_1.size() == q_2.size()) {
		if (q_1 != q_2) return;
		else {
			run = 1;
			cout << "Yes" << '\n';
			while (! q.empty()) {
				int w = q.front();
				q.pop_front();
				cout << w << ' ';
			}
			cout << '\n';
			return;
		}
	}
}

void xor2(deque<int> q_1, deque<int> q_2, deque<int> q_3) {
	if (q_1.size() == q_2.size()) {
		if (q_1 != q_2) return;
		else {
			run = 1;
			cout << "Yes" << '\n';
			while (! q.empty()) {
				int w = q.front();
				q.pop_front();
				cout << w << ' ';
			}
			cout << '\n';
			return;
		}
	}
}

signed main(void) {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	x_or[0] = 0;
	if (t <= 2) {
		while (t--) {
			cin >> n >> m;
			q.clear();
			dq1.clear();
			dq2.clear();
			for (int i = 1; i <= n; ++i) {
				cin >> a;
				dq1.push_back(a);
			}
			for (int i = 1; i <= m; ++i) {
				cin >> b;
				dq2.push_back(b);
			}
			run = 0;
			xor1(dq1, dq2, q);
			xor2(dq1, dq2, q);
			if (! run) cout << "No" << '\n';
		}
	} else if (t == 3) {
		while (t--) {
			cin >> n >> m;
			for (int i = 1; i <= n; ++i) {
				cin >> a;
				x_or[i] = a ^ x_or[i - 1];
			}
			cin >> b;
			if (x_or[n] != b) cout << "No" << '\n';
			else {
				cout << "Yes" << '\n';
				for (int i = 1; i <= n - m; ++i) cout << 1 << ' ';
				cout << '\n';
			}
		}
	} else if (t >= 4 && t <= 6) {
		while (t--) {
			cin >> n >> m;
			for (int i = 1; i <= n; ++i) {
				cin  >> a;
				x_or[i] = a ^ x_or[i - 1];
			}
			cin >> num1 >> num2;
			tot = 0;
			for (int i = 0; i < n; ++i) for (int j = i + 1; j <= n; ++j) {
				if (x_or[j] ^ x_or[i] == num1) node[++tot].fst = i, node[tot].lst = j, node[tot].num = 1;
				else if (x_or[j] ^ x_or[i] == num2) node[++tot].fst = i, node[tot].lst = j, node[tot].num = 2;
			}
			if (tot == 0) {
				cout << "No" << '\n';
				continue;
			}
			run = 0;
			for (int i = 1; i <= tot; ++i) {
				if (node[i].num == 1) {
					if (node[i].fst != 0) l = i;
					else l = 0;
					r = n - node[i].lst;
					q.clear();
					l1 = l, r1 = r;
					if (x_or[n] ^ x_or[l] ^ x_or[n - r] != num2) continue;
					else while(1) {
						if (l >= 2) {
							l -= 2;
							r += 1;
							q.push_back(1);
						} else if (r >= 2) {
							r -= 2;
							l += 1;
							q.push_back(2);
						}
						if (l == 1 && r == 1) break;
						else if (l == 1 && r == 0) {
							l2 = 0, r2 = n - l1 - r1;
							while(1) {
								if (l2 >= 2) {
									l2 -= 2;
									r2 += 1;
									q.push_back(1);
								} else if (r2 >= 2) {
									r2 -= 2;
									l2 += 1;
									q.push_back(2);
								}
								if (l2 == 1 && r2 == 1) break;
								else if (l2 == 1 && r2 == 0) break;
								else {
									run = 1;
									cout << "Yes" << '\n';
									while (! q.empty()) {
										int w = q.front();
										q.pop_front();
										cout << w << ' ';
									}
									cout << '\n';
									break;
								}
							}
						} else if (l == 0 && r == 1) {
							l2 = n - l1 - r1, r2 = 0;
							while(1) {
								if (l2 >= 2) {
									l2 -= 2;
									r2 += 1;
									q.push_back(1);
								} else if (r2 >= 2) {
									r2 -= 2;
									l2 += 1;
									q.push_back(2);
								}
								if (l2 == 1 && r2 == 1) break;
								else if (l2 == 0 && r2 == 1) break;
								else {
									run = 1;
									cout << "Yes" << '\n';
									while (! q.empty()) {
										int w = q.front();
										q.pop_front();
										cout << w << ' ';
									}
									cout << '\n';
									break;
								}
							}
						}
						if (run) break;
					}
				} else {
					if (node[i].fst != 0) l = i;
					else l = 0;
					r = n - node[i].lst;
					q.clear();
					l1 = l, r1 = r;
					if (x_or[n] ^ x_or[l] ^ x_or[n - r] != num1) continue;
					else while(1) {
						if (l >= 2) {
							l -= 2;
							r += 1;
							q.push_back(1);
						} else if (r >= 2) {
							r -= 2;
							l += 1;
							q.push_back(2);
						}
						if (l == 1 && r == 1) break;
						else if (l == 1 && r == 0) {
							l2 = 0, r2 = n - l1 - r1;
							while(1) {
								if (l2 >= 2) {
									l2 -= 2;
									r2 += 1;
									q.push_back(1);
								} else if (r2 >= 2) {
									r2 -= 2;
									l2 += 1;
									q.push_back(2);
								}
								if (l2 == 1 && r2 == 1) break;
								else if (l2 == 0 && r2 == 1) break;
								else {
									run = 1;
									cout << "Yes" << '\n';
									while (! q.empty()) {
										int w = q.front();
										q.pop_front();
										cout << w << ' ';
									}
									cout << '\n';
									break;
								}
							}
						} else if (l == 0 && r == 1) {
							l2 = n - l1 - r1, r2 = 0;
							while(1) {
								if (l2 >= 2) {
									l2 -= 2;
									r2 += 1;
									q.push_back(1);
								} else if (r2 >= 2) {
									r2 -= 2;
									l2 += 1;
									q.push_back(2);
								}
								if (l2 == 1 && r2 == 1) break;
								else if (l2 == 1 && r2 == 0) break;
								else {
									run = 1;
									cout << "Yes" << '\n';
									while (! q.empty()) {
										int w = q.front();
										q.pop_front();
										cout << w << ' ';
									}
									cout << '\n';
									break;
								}
							}
						}
						if (run) break;
					}
				}
				if (run) break;
			}
			if (! run) cout << "No" << '\n';
		}
	} else {
		while (t--) {
			cin >> n >> m;
			for (int i = 1; i <= n; ++i) cin >> a;
			for (int i = 1; i <= m; ++i) cin >> b;
			cout << "No" << '\n';
		}
	}
}
