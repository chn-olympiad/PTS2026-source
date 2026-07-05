#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
	return;
}
vector<int> perm(int n) {
	vector<int> pre(n, 0), suf(n, 0), ans(n, -1);
	int pos0 = 0;
	pre[n - 1] = n;
	for (int i = n - 2; i >= 0; i--) {
		pre[i] = query(0, i);
		if (pre[i] == 0) {
			pos0 = i + 1;
			break;
		}
	}
	suf[0] = n;
	for (int i = 1; i <= pos0; i++) {
		suf[i] = query(i, n - 1);
	}
//	cout << "pre :";
//	for (int i = 0; i < n; i++) {
//		cout << ' ' << pre[i];
//	}
//	cout << endl;
//	cout << "suf :";
//	for (int i = 0; i < n; i++) {
//		cout << ' ' << suf[i];
//	}
//	cout << endl;
	ans[pos0] = 0;
	vector<pair<int, int> > new_ele;
	for (int i = pos0 + 1; i < n; i++) {
		if (pre[i] != pre[i - 1]) {
			new_ele.push_back({pre[i - 1], i});
			ans[i] = pre[i - 1];
		}
	}
//	cout << "new_ele:\n";
//	for (pair<int, int> i : new_ele) {
//		cout << i.first << ' ' << i.second << endl;
//	}
	for (int i = pos0 - 1; i >= 0; i--) {
		if (suf[i] != suf[i + 1]) {
			new_ele.push_back({suf[i + 1], i});
			ans[i] = suf[i + 1];
		}
	}
//	cout << "new_ele:\n";
//	for (pair<int, int> i : new_ele) {
//		cout << i.first << ' ' << i.second << endl;
//	}
	sort(new_ele.begin(), new_ele.end());
//	cout << "new_ele:\n";
//	for (pair<int, int> i : new_ele) {
//		cout << i.first << ' ' << i.second << endl;
//	}
	vector<int> empty_pos;
	int l = pos0, r = pos0;
	for (pair<int, int> i : new_ele) {
		if (i.first == 0) {
			continue;
		}
//		cout << "c " << i.first << ' ' << i.second << endl;
//		cout << "l=" << l << " r=" << r << endl;
		if (i.second > r) {
			while (r < i.second) {
				empty_pos.push_back(++r);
			}
			empty_pos.pop_back();
		} else {
			while (l > i.second) {
				empty_pos.push_back(--l);
			}
			empty_pos.pop_back();
		}
		int tar = min(pre[r], suf[l]) - 1;
//		cout << l << "~" << r << endl;
//		cout << tar << " => " << i.first << endl;
//		cout << "empty_pos :";
//		for (int i : empty_pos) {
//			cout << ' ' << i;
//		}
//		cout << endl;
		for (int j = tar; j > i.first; j--) {
			ans[empty_pos.back()] = j;
			empty_pos.pop_back();
		}
	}
//	cout << "ans :";
//	for (int i = 0; i < n; i++) {
//		cout << ' ' << ans[i];
//	}
//	cout << endl;
	return ans;
}

/*

交互；伪交互的传统；大 DS

0:25 想出 T1，有趣
1:10 写完，过样例
1:20 拍出一个 corner，修了
1:30 大概过拍了



gen:

#include <bits/stdc++.h>
using namespace std;
int main() {
	srand(time(0));
	int T = 40;
	cout << 0 << ' ' << T << endl;
	while (T--) {
		int n = rand() % 499 + 2;
		vector<int> a;
		for (int i = 0; i < n; i++) {
			a.push_back(i);
		}
		random_shuffle(a.begin(), a.end());
		cout << n << endl;
		for (int i : a) {
			cout << i << ' ';
		}
		cout << endl;
	}
	return 0;
}

pai:

#include <bits/stdc++.h>
using namespace std;
int main() {
	system("g++ gen.cpp -o gen -std=gnu++14 -O2 -static -Wall -Wextra");
	system("g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall -Wextra");
	int t = 0;
	while (1) {
		cout << "Testing " << ++t << ". ";
		cout.flush();
		system("./gen > perm.in");
		if (system("./perm < perm.in")) {
			break;
		}
	}
	return 0;
}

perm.h:

#ifndef PERM_H
#define PERM_H

#include <vector>

void init(int c, int t);
std::vector<int> perm(int n);
int query(int l, int r);

#endif // PERM_H

grader.cpp:

#include <bits/stdc++.h>
#include "perm.h"

namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j]
//		, std::cout << p[j] << ' '
		;
//        std::cout << std::endl;
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 1;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << __LINE__ << std::endl;
                return 1;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << __LINE__ << std::endl;
                    return 1;
                }
            }
        m = std::max(m, grader::m);
        if (grader::m > n) {
            std::cout << "Too many Querys. " << grader::m << ">" << n << std::endl;
			return 1;
        }
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}

*/
