#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
#define mid ((l + r) >> 1)
#define MID ((l + r + 1) >> 1)
#define lowbit(x) (x & -x)

using namespace std;

constexpr int N = 1e5 + 5;

int C;
int a[N], buc[N], qry[N];
bool flag[N];

void init(int c, int t) {
	assert(t > 0);
	C = c;
}

int m;
struct Node {
	int p, w, val;
	bool operator<(const Node& t) const {
		return w < t.w;
	}
} p[N];

vector<int> perm(int n) {
	memset(a, 0, sizeof(a));
	memset(buc, 0, sizeof(buc));
	memset(flag, false, sizeof(flag));
	fill(qry, qry + n + 1, -1);
	int l = 0;
	qry[n - 1] = n;
	for (int i = n - 2; i >= 0; --i) {
		qry[i] = query(0, i);
		if (qry[i] == 0) {
			l = i + 1;
			break;
		}
	}
	if (l > 0) {
		qry[0] = n;
	}
	for (int i = 1; i < l; ++i) {
		qry[i] = query(i, n - 1);
	}
	a[l] = m = 0; // here clear
	flag[l] = true;
	queue<int> q;
	int w = qry[l];
	for (int i = l + 1; i < n; ++i) {
		int val = qry[i];
		if (val > w) {
			a[i] = p[++m].w = w;
			p[m].p = i;
			flag[i] = true;
			p[m].val = w = val;
		}
	}
	w = query(l, n - 1);
	for (int i = l - 1; i >= 0; --i) {
		int val = qry[i];
		if (val > w) {
			a[i] = p[++m].w = w;
			p[m].p = i;
			flag[i] = true;
			p[m].val = w = val;
		}
	}
	sort(p + 1, p + m + 1);
	int L = l, R = l;
	for (int i = 1, lst = 0; i <= m; ++i) {
		if (p[i].p < L) {
			for (int j = L - 1; j > p[i].p; --j) {
				q.push(j);
			}
			L = p[i].p;
		} else {
			for (int j = R + 1; j < p[i].p; ++j) {
				q.push(j);
			}
			R = p[i].p;
		}
		for (int j = lst + 1; j < p[i].w && !q.empty(); ++j) {
			assert(flag[q.front()] == false);
			a[q.front()] = j;
			flag[q.front()] = true;
			q.pop();
		}
		lst = p[i].w;
	}
	for (int i = 0; i < n; ++i) {
		if (flag[i]) ++buc[a[i]];
	}
	for (int i = 0, j = 0; i < n; ++i) {
		while (buc[j]) ++j;
		if (!flag[i]) a[i] = j, ++j;
	}
	vector<int> ans(n);
	for (int i = 0; i < n; ++i) {
		ans[i] = a[i];
	}
	return ans;
}
//#include <bits/stdc++.h>
//#define ll long long
//#define mid ((l + r) >> 1)
//#define MID ((l + r + 1) >> 1)
//#define lowbit(x) (x & -x)
//
//using namespace std;
//
//constexpr int N = 1e5 + 5;
//
//int query(int l, int r);
//
//int C;
//int a[N], buc[N], qry[N];
//bool flag[N];
//
//void init(int c, int t) {
//	assert(t > 0);
////	assert(t <= 10);
//	C = c;
//}
//
//int m;
//struct Node {
//	int p, w, val;
//	bool operator<(const Node& t) const {
//		return w < t.w;
//	}
//} p[N];
//
//vector<int> perm(int n) {
//	memset(a, 0, sizeof(a));
//	memset(buc, 0, sizeof(buc));
//	memset(flag, false, sizeof(flag));
//	fill(qry, qry + n + 1, -1);
//	if (C >= 9 && C <= 12) {
//		int p = n;
//		for (int i = 1; i < n; ++i) {
//			int w = query(i, n - 1);
//			a[i - 1] = w;
//			if (w == 0) {
//				p = i - 1;
//				break;
//			}
//		}
//		for (int i = n - 2; i >= p; --i) {
//			int w = query(0, i);
//			a[i + 1] = w;
//		}
//		if (p == n) {
//			a[n - 1] = 0;
//		}
//	} else if (C >= 13 && C <= 14) {
//		int l = 0, r = n - 1;
//		while (l < r) {
//			if (query(0, mid) > 0) {
//				r = mid;
//			} else {
//				l = mid + 1;
//			}
//		}
//		a[l] = 0; // here
//		flag[l] = true;
//		int L = l, R = l, w = 1;
//		queue<int> q;
//		while (w < n) {
//			if (query(0, R) == w) {
//				assert(R < n - 1);
//				l = R + 1, r = n - 1;
//				while (l < r) {
//					if (query(L, mid) > w) {
//						r = mid;
//					} else {
//						l = mid + 1;
//					}
//				}
//				a[l] = w;
//				flag[l] = true;
//				w = query(L, l); // new w
//				for (int i = R + 1; i < l; ++i) {
//					q.push(i);
//				}
//				R = l;
//			} else {
//				assert(L > 0);
//				l = 0, r = L - 1;
//				while (l < r) {
//					if (query(MID, R) > w) {
//						l = MID;
//					} else {
//						r = MID - 1;
//					}
//				}
//				a[l] = w;
//				flag[l] = true;
//				w = query(l, R); // new w
//				for (int i = l + 1; i < L; ++i) {
//					q.push(i);
//				}
//				L = l;
//			}
//			for (int i = a[l] + 1; i < w; ++i) {
//				a[q.front()] = i;
//				flag[q.front()] = true;
//				q.pop();
//			}
//		}
//		for (int i = 0; i < n; ++i) {
//			if (flag[i]) ++buc[a[i]];
//		}
//		for (int i = 0, j = 0; i < n; ++i) {
//			while (buc[j]) ++j;
//			if (!flag[i]) a[i] = j;
//		}
//	} else {
//		int l = 0;
//		qry[n - 1] = n;
//		for (int i = n - 2; i >= 0; --i) {
//			qry[i] = query(0, i);
//			if (qry[i] == 0) {
//				l = i + 1;
//				break;
//			}
//		}
//		if (l > 0) {
//			qry[0] = n;
//		}
//		for (int i = 1; i < l; ++i) {
//			qry[i] = query(i, n - 1);
//		}
//		a[l] = m = 0; // here clear
//		flag[l] = true;
//		queue<int> q;
//		int w = qry[l];
//		for (int i = l + 1; i < n; ++i) {
//			int val = qry[i];
//			if (val > w) {
//				a[i] = p[++m].w = w;
//				p[m].p = i;
//				flag[i] = true;
//				p[m].val = w = val;
//			}
//		}
//		w = query(l, n - 1);
//		for (int i = l - 1; i >= 0; --i) {
//			int val = qry[i];
//			if (val > w) {
//				a[i] = p[++m].w = w;
//				p[m].p = i;
//				flag[i] = true;
//				p[m].val = w = val;
//			}
//		}
//		sort(p + 1, p + m + 1);
//		int L = l, R = l;
////		cerr << "debug: " << l << '\n';
////		for (int i = 1; i <= m; ++i) {
////			cerr << p[i].p << '\n';
////		}
////		cerr << "end\n";
//		for (int i = 1, lst = 0; i <= m; ++i) {
////			cerr << "???: " << p[i].p << ' ' << p[i].w << ' ' << p[i].val << '\n';
//			if (p[i].p < L) {
//				for (int j = L - 1; j > p[i].p; --j) {
//					q.push(j);
//				}
//				L = p[i].p;
//			} else {
//				for (int j = R + 1; j < p[i].p; ++j) {
//					q.push(j);
//				}
//				R = p[i].p;
//			}
//			for (int j = lst + 1; j < p[i].w && !q.empty(); ++j) {
//				assert(flag[q.front()] == false);
//				a[q.front()] = j;
//				flag[q.front()] = true;
//				q.pop();
//			}
//			lst = p[i].w;
//		}
//		for (int i = 0; i < n; ++i) {
//			if (flag[i]) ++buc[a[i]];
//		}
//		for (int i = 0, j = 0; i < n; ++i) {
//			while (buc[j]) ++j;
//			if (!flag[i]) a[i] = j, ++j;
//		}
//	}
//	vector<int> ans(n);
//	for (int i = 0; i < n; ++i) {
//		ans[i] = a[i];
////		cerr << ans[i] << " \n"[i == n - 1];
//	}
//	return ans;
//}
//
//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
//        if (l < 0 or r > n - 1 or l > r) {
//            std::cout << "Invalid operation." << std::endl;
//            assert(false);
//            exit(0);
//        }
//        m++;
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
//int query (int l, int r) {
//    return grader::query(l, r);
//}
//
//signed main() {
//	freopen("data.in", "r", stdin);
//	freopen("sol.out", "w", stdout);
//	std::ios::sync_with_stdio(false);
//	cin.tie(nullptr);
//    int c, t, m = 0;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n;
//        std::cin >> n;
//        std::vector<int> p(n);
//        for (int j = 0; j < n; j++) std::cin >> p[j];
//        grader::n = n;
//        grader::m = 0;
//        grader::p = p;
////        double S = clock();
//        auto q = perm(n);
////        cerr << clock() - S << '\n';
//        if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            assert(false);
//            return 0;
//        }
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                assert(false);
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    cerr << n << '\n';
//                    assert(false);
//                    return 0;
//                }
//            }
//        assert(grader::m <= n);
//        m = std::max(m, grader::m);
//    }
//    std::cout << "Correct.\n" /*<< m << std::endl*/;
//    return 0;
//}
