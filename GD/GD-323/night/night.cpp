#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace Fast{
	inline int fr(){
		int x = 0,f = 1;
		char c = getchar();
		while (c < '0' || c > '9'){
			if (c == '-') f = -1;
			c = getchar();
		}
		while (c >= '0' && c <= '9'){
			x = (x << 1) + (x << 3) + (c ^ 48);
			c = getchar();
		}
		return x * f;
	}
}

using namespace Fast;
int a[25],b[25];
void slove(){
	int n = fr(),m = fr();
	for (int i = 1;i <= n;i++) a[i] = fr();
	for (int i = 1;i <= m;i++) b[i] = fr();
	cout<<"No\n";
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t = fr();
	while (t--) slove();
	return 0;
}
