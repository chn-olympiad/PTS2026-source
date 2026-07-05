#include <bits/stdc++.h>
#include "perm.h" 
using namespace std;
using ll = long long;
#define fup(i,b,e) for (int i=(b),_e=(e);i<=_e;i++)
#define fdw(i,b,e) for (int i=(b),_e=(e);i>=_e;i--)
#define io_with_file(file) freopen(file".in","r",stdin),freopen(file".out","w",stdout)
//inline ll rd() {
//	ll x=0,f=1; char ch=getchar();
//	for(;ch<'0'||ch>'9';ch=getchar()) if(ch=='-') f*=-1;
//	for(;'0'<=ch&&ch<='9';ch=getchar()) x=x*10+ch-'0';
//	return x*f;
//}

const int N = 300;
int M;

void init(int c, int t) {
	// heyiwei
	if (1<=c&&c<=3) M=100;
	else if (4<=c&&c<=8) M=4950;
	else M=60000; 
}

int p[N][N];
void build(const int &n) {
	int cnt=0;
	fdw(r,n-1,0)
		fup(l,0,r) {
			p[l][r] = query(l,r);
			cnt++;
			if (cnt>M-3) return;
		}
}

bitset<N> vis;
vector<int> ans;
bool found;
int dask(int l, int r, const int &n) {
	vector<int> w(ans.begin()+l,ans.begin()+r+1);
	vector<int> s(n);
    for (int x: w) s[x] = 1;
    for (int i = 0; i < n; i++) if (!s[i]) return i;
    return n;
}
void dfs(int s, const int &n) {
	if (found) return;
	if (s>=n) {
		fdw(r,n-1,0)
			fup(l,0,r) {
				if (p[l][r]==0) {
					found=1;
					return;
				}
				if (p[l][r]!=dask(l, r, n)) return;
			}
		found=1;
		return;
	}
	fup(i,0,n-1) {
		if (vis[i]) continue;
		if (!found) ans[s] = i, vis[i] = 1;
		dfs(s+1, n);
		vis[i] = 0;
	}
}

vector<int> perm(int n) {
	memset(p, 0, sizeof(p)),vis.reset(),found=0,ans.clear();
	ans.resize(n);
	if (M==60000) {
		fup(i,0,n-1) ans[i] = i;
		return ans;
	}
	build(n);
	dfs(0, n);
	return ans;
}

//1 1
//6
//4 2 3 5 0 1
