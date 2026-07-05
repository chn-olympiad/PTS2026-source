#include "perm.h"
#include<bits/stdc++.h>
#define pb push_back
#define popcnt __builtin_popcountll

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 3e4+5;
int p[N], pre[N], suf[N], lim[N], flag[N]; // flag: unused element
map<PII, int> mp;

void init(int c, int t){
	return;
}

int ask(int l, int r){return query(l-1, r-1);}

inline bool cmp(int x, int y){return lim[x]<lim[y];}

vector<int> perm(int n){
	mp.clear();
	memset(pre, 0, sizeof(pre)), memset(flag, 0, sizeof(flag)), memset(suf, 0, sizeof(suf));
	pre[0] = suf[n+1] = n+1;
	for (int i = 1;i<=n;i++) p[i] = -1;
	int p0 = 1;
	for (int i = n;i>=2;i--){
		suf[i] = ask(1, i-1);
		if (!suf[i]){p0 = i; break;}
	}
	for (int i = 1;i<p0;i++) pre[i] = ask(i+1, n);
	for (int i = 1;i<=n;i++) if (suf[i]!=suf[i+1]) p[i] = suf[i], flag[p[i]] = 1;
	for (int i = 1;i<=n;i++) if (pre[i]!=pre[i-1]) p[i] = pre[i], flag[p[i]] = 1;
	vint vec;
	for (int i = 1;i<=n;i++) if (p[i] == -1) lim[i] = max(pre[i], suf[i]), vec.pb(i);
	sort(vec.begin(), vec.end(), cmp); int t = 0;
	for (int i = 0;i<n;i++) if (!flag[i]) p[vec[t++]] = i;
	vint ans;
	for (int i = 1;i<=n;i++) ans.pb(p[i]);
	return ans;
}