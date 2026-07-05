//SN-0067 齐君豪  西安市含光中学 
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 260;

int c, t;
int n, m, a[N], b[N];
int work[N];
deque<int> q;
vector<int> num;

bool dfs(int len) {
	if(len == n - m + 1) {
		num.clear();
		int j = 1;
		bool f = true;
		while(!q.empty()) {
			int x = q.front();
			q.pop_front();
			num.push_back(x);
			if(x != b[j]) {
				f = false;
				break;
			}
			j++;
		}
		if(f)
			return true;
		for(int k = num.size() - 1; k >= 0; k--)
			q.push_front(num[k]);
		return false;
	}
	int x = q.front();
	q.pop_front();
	int y = q.front();
	q.pop_front();
	q.push_back(x ^ y);
	if(dfs(len + 1)){
		work[len] = 1;
		return true;
	}
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	x = q.back();
	q.pop_back();
	y = q.back();
	q.pop_back();
	q.push_front(x ^ y);
	if(dfs(len + 1)){
		work[len] = 2;
		return true;
	}
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
}

void solve() {
	scanf("%d%d", &n, &m);
	for(int i = 1; i <= n; i++)
		scanf("%d", &a[i]);
	for(int i = 1; i <= m; i++)
		scanf("%d", &b[i]);
	if(m == 1) {
		bool flag = true;
		int cnt = 0;
		for(int i = 1; i <= n; i++)
			cnt ^= a[i];
		if(cnt != b[1]) {
			printf("No\n");
		} else {
			printf("Yes\n");
			for(int i = 1; i < n; i++)
				printf("%d ", 1);
			printf("\n");
		} 
		return;
	}
	while(!q.empty())
		q.pop_back();
	for(int i = 1; i <= n; i++)
		q.push_back(a[i]);
	num.clear();
	if(dfs(1)) {
		printf("Yes\n");
		for(int i = 1; i <= n - m; i++)
			printf("%d ", work[i]);
		printf("\n");
	} else {
		printf("No\n");
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &c, &t);
	while(t--)
		solve();
	return 0;
}
