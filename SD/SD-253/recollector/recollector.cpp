#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define fup(i,b,e) for (int i=(b),_e=(e);i<=_e;i++)
#define fdw(i,b,e) for (int i=(b),_e=(e);i>=_e;i--)

#define FL "recollector"
inline void FOP() {
	freopen(FL".in", "r", stdin);
	freopen(FL".out", "w", stdout);
}

inline ll rd() {
	ll x=0, f=1; char ch=getchar();
	for (;ch<'0'||ch>'9';ch=getchar()) if (ch=='-') f=-1;
	for (;ch>='0'&&ch<='9';ch=getchar()) x*=10,x+=ch-'0';
	return x*f;
}

int main() {
	FOP();
	while (true);
	return 0;
}
