#include <stdio.h>
#include <iostream>
#include <string>
#include <bitset>
#include <vector>

constexpr int INF = 0x3f3f3f3f;
constexpr int N = 205;
constexpr int B = 101;
constexpr int S = 10000019;
std::bitset<N> s;
int k;
int a[N];
int b[N];
int fail[N];
int end[N];

struct State {
	int a;
	int b;
	int len;
	bool match;
};

struct Node {
	State s;
	State fa;
	bool c;
};

int hash(const State x) {
	const int y = (((x.a * B + x.b) * B + x.len) * 2 + x.match) % S;
	return y < 0? y + S: y;
}

bool operator == (const State x, const State y)
{
	return x.a == y.a && x.b == y.b && x.len == y.len && x.match == y.match;
}
//
//bool operator < (const State x, const State y)
//{
//	if (x.a == y.a) {
//		if (x.b == y.b) {
//			if (x.len == y.len)
//				return x.match < y.match;
//			return x.len < y.len;
//		}
//		return x.b < y.b;
//	}
//	return x.a < y.a;
//}

int q_end;
State queue[10000000];
std::vector<Node> table[S + 3];

void insert(const State t, const State fa, const bool c)
{
	if (t.a > k)
		return;
	const int x = hash(t);
	for (const Node nd: table[x])
		if (t == nd.s)
			return;
	table[x].push_back(Node{t, fa, c});
	++q_end;
	queue[q_end] = t;
}

void printans(const State cur)
{
	if (cur.a == 0 && cur.b == 0 && cur.len == 0 && !cur.match)
		return;
	const int x = hash(cur);
	Node tmp;
	for (const Node nd:table[x]) {
		if (cur == nd.s) {
			tmp = nd;
			break;
		}
	}
	printans(tmp.fa);
	std::cout << char('0' + tmp.c);
}

int main()
{
	std::iostream::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cerr.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c;
	std::cin >> c;
	int T;
	std::cin >> T;
	while (T--) {
		int n;
		std::cin >> n;
		std::cin >> k;
		std::string ori_s;
		std::cin >> ori_s;
		for (int i = 0; i < n; ++i)
			s[i] = ori_s[i] - '0';
		for (int i = 0; i < n; ++i) {
			if (s[i] == 0) {
				a[i] = i;
				b[i] = 0;
			} else {
				a[i] = i;
				b[i] = 1;
			}
			s[i] = 1 - s[i];
			for (int j = 1; j <= i + 1; ++j) {
				int k = 0;
				for (; k <= i - j; ++k) {
					if (s[j + k] < s[k]) {
						a[i] += i - j;
						++b[i];
						break;
					}
					if (s[j + k] > s[k]) {
						a[i] += k;
						break;
					}
				}
				if (k > i - j) {
					fail[i] = i + 1 - j;
					break;
				}
			}
			s[i] = 1 - s[i];
		}
		int a_match = n - 1;
		int b_match = 0;
		int match_jump;
		for (int j = 1; j <= n; ++j) {
			int k = 0;
			for (; k < n - j; ++k) {
				if (s[j + k] < s[k]) {
					a_match += n - j - 1;
					++b_match;
					break;
				}
				if (s[j + k] > s[k]) {
					a_match += k;
					break;
				}
			}
			if (k >= n - j) {
				match_jump = n - j;
				break;
			}
		}
		for (int i = 0; i < n; ++i) {
			end[i] = i;
			for (int j = 1; j <= i; ++j) {
				int k = 0;
				for (; k < i - j; ++k) {
					if (s[j + k] < s[k]) {
						end[i] += i - j;
						break;
					}
					if (s[j + k] > s[k]) {
						end[i] += k;
						break;
					}
				}
				if (k >= i - j)
					end[i] += i - j;
			}
		}
		q_end = 0;
		insert(State{0, 0, 0, false}, State{0,0,0,false}, 0);
		State final{-1,-1,-1,false};
		for (int _ = 1; _ <= q_end; ++_) {
			const State cur = queue[_];
			if (cur.match && cur.a + end[cur.len] == k) {
				final = cur;
				break;
			}
			insert(State{cur.a + a[cur.len] + cur.b + b[cur.len], cur.b + b[cur.len], fail[cur.len], cur.match}, cur, 1 - s[cur.len]);
			if (cur.len == n - 1)
				insert(State{cur.a + a_match + cur.b + b_match, cur.b + b_match, match_jump, true}, cur, s[n - 1]);
			else
				insert(State{cur.a + cur.b, cur.b, cur.len + 1, cur.match}, cur, s[cur.len]);
		}
		if (final.a == -1) {
			std::cout << "Impossible\n";
		} else {
			printans(final);
			std::cout << '\n';
		}
	}
	return 0;
}

