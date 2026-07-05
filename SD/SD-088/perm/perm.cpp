#include"perm.h"
#include<bits/stdc++.h>
//#define int long long
#define ll long long
#define PII pair<int, int>
#define Kg putchar(' ')
#define Ed putchar('\n')
//bool __begin__;
using namespace std;
const ll N = 2e5 + 10, inf = 1e9, INF = 1e18;
template<class T> inline void read(T &x){x = 0;int f = 1;char ch = getchar();for(; ch < '0' || ch > '9'; ch = getchar()){if(ch == '-'){f = -1;}}for(; ch >= '0' && ch <= '9'; ch = getchar()){x = (x << 3) + (x << 1) + (ch ^ 48);}x *= f;}
template<class T> inline void print(T x){if(x < 0){putchar('-'), print(-x);}else if(x < 10){putchar(x ^ 48);}else{print(x / 10), putchar(x % 10 + '0');}}
int C, T;
void init(int c, int t){C = c, T = t;return;}
vector<int>vt;
int q[N], tp;
int a[N];
map<PII, int>mp, bj;
int mxx[N], skk[N];
int x;
int NNN;
int QEY(int l, int r){
	if(bj[{l, r}]){
		return mp[{l, r}];
	}
	bj[{l, r}] = 1;
	x = mp[{l, r}] = query(l, r);
	if(r == NNN - 1) skk[l] = 1;
	mxx[l] = max(mxx[l], x);
	return x;
}
std::vector<int> perm(int n){
	NNN = n;
	mp.clear(), bj.clear();
	for(int i = 0; i < n; i++) a[i] = mxx[i] = -1, skk[i] = 0;
	int l = 0, r = n - 1, mid = 0, as = -1;
	while(l <= r){
		mid = (l + r) >> 1;
		if(QEY(0, mid)) r = mid - 1, as = mid;
		else l = mid + 1;
	}a[as] = 0;
	tp = 0;
	for(int i = 1, mn = as, mx = as, xx = 1; i < n; i++){
		if(i < xx){
			a[q[tp--]] = i;
			continue;
		}
		int FUU = (mxx[mn] > i || mn == 0);
		if(!FUU && !skk[mn]) FUU = (QEY(mn, n - 1) > i);
		if(FUU){
			if(QEY(mn, mx + 1) > i) as = mx + 1;
			else if(QEY(mn, mx + 2) > i) as = mx + 2;
			else if(QEY(mn, mx + 3) > i) as = mx + 3;
			else{
				l = mx + 4, r = n - 1;
				while(l <= r){
					mid = (l + r) >> 1;
					if(QEY(mn, mid) > i) r = mid - 1, as = mid;
					else l = mid + 1;
				}
			}a[as] = i;
			for(int j = mx + 1; j < as; j++){
				q[++tp] = j;
			}mx = as;
		}
		else{
			if(QEY(mn - 1, mx) > i) as = mn - 1;
			else if(QEY(mn - 2, mx) > i) as = mn - 2;
			else if(QEY(mn - 3, mx) > i) as = mn - 3;
			else{
				l = 0, r = mn - 4;
				while(l <= r){
					mid = (l + r) >> 1;
					if(QEY(mid, mx) > i) l = mid + 1, as = mid;
					else r = mid - 1;
				}
			}a[as] = i;
			for(int j = as + 1; j < mn; j++){
				q[++tp] = j;
			}mn = as;
		}
		xx = QEY(mn, mx);
	}
	vt.clear();
	for(int i = 0; i < n; i++) vt.push_back(a[i]);
//	for(int i = 0; i < n; i++) print(a[i]), Kg;
//	Ed;
    return vt;
}

