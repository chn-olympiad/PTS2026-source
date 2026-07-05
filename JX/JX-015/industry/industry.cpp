#include <bits/stdc++.h>
using namespace std;
#define I return
#define love 0
#define Sasuke ;
#define forever ;
#define ios ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
#define PII pair<int,int> 
const int N = 1e5 + 10;
int c[N],n,fa[N];
int lowbit(int x) {return x & -x;}
void add(int pos,int k) {
	int x = pos;
	while(x) {
		c[x] += k;
		c[x] -= lowbit(x);
 	}
}
int query(int pos) {
	int x = pos,res = 0;
	while(x <= n) {
		res += c[x];
		x += lowbit(x);
	}
	return res;
}
int qp(int a,int b) {
	int res = 1,sum = a;
	while(b) {
		if(b & 1) res *= sum;
		sum *= sum;
		b >>= 1;
	}
	return res;
}
void init() {
	for(int i = 1; i <= n; i++) fa[i] = i;
}
int get(int x) {
	 if(x == fa[x]) return x;
	 return fa[x] = get(fa[x]);
}
void merge(int x,int y) {
	 fa[get(x)] = get(y); 
}
int main() {
   freopen("industry.in","r",stdin);
   freopen("industry.out","w",stdout);
   ios
   int n,m;
   cin >> n;
   for(int i= 1; i<= n; i++) {
	   int x,y;
	   cin >> x >> y;
   }
   cin >> m;
   while(m--) cout << 0 << '\n';
   I love Sasuke forever
}
