

#include <algorithm>
#include <cstdio>
#include <iostream>
#include <vector>

using namespace std;

const int N = 114514;

int c;
int n;
int m;
int nowRt;
vector<int> tree[N];
vector<vector<int>> nums;
vector<int> magic;
vector<vector<int>> res;

int my_compare (int one, int two) {
	for (int i = 0; i < nums[one].size() && i < nums[two].size(); i++) {
		int ans = my_compare (nums[one][i], nums[two][i]);
		if (ans != 0) {
			return ans;
		}
	}
	
	if (nums[one].size() < nums[two].size()) {
		return -1;
	}
	if (nums[one].size() > nums[two].size()) {
		return 1;
	}
	return 0;
}

bool cmp (int one, int two) {
	return (my_compare (one, two) == 1);
}

void dfs (int now, int dad) {
	if (now != nowRt && tree[now].size() == 1) {
		return;
	}
	
	for (auto son : tree[now]) {
		if (son == dad) {
			continue;
		}
		
		dfs (son, now);
		nums[now].push_back(son);
	}
	sort (nums[now].begin(), nums[now].end(), cmp);
}

int main () {
	
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	
	scanf ("%d %d", &c, &n);
	int u, v;
	for (int i = 1; i < n; i++) {
		scanf ("%d %d", &u, &v);
		tree[u].push_back(v);
		tree[v].push_back(u);
	}
	
	nums.resize(n + 1);
	magic.resize(n + 1);
	res.resize(n + 1);
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			magic[j] = j;
			nums[j].clear();
		}
		nowRt = i;
		dfs (i, 0);
		sort (magic.begin() + 1, magic.end(), cmp);
		res[i].resize(n + 1);
		res[i][magic[1]] = 1;
		for (int j = 2; j <= n; j++) {
			if (my_compare (magic[j], magic[j - 1]) == 0) {
				res[i][magic[j]] = res[i][magic[j - 1]];
			}
			else {
				res[i][magic[j]] = j;
			}
		}
	}
	
	scanf ("%d", &m);
	int s, t, o1, o2, r;
	for (int i = 1; i <= m; i++) {
		scanf ("%d %d %d %d %d", &s, &t, &o1, &o2, &r);
		if (res[s][t] <= r) {
			printf ("1\n");
		}
		else {
			printf ("0\n");
		}
	}
	
	return 0;
}