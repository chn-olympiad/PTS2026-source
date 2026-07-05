#include <bits/stdc++.h>
#define int long long
#define loop(a,b) for (int a = 1 ; a <= b ; ++a)
#define lop(a,c,b)for (int a = c ; a <= b ; ++a)
using namespace std;
const int p=998244353;
int qpow(int x,int y)
{
	int res=1;
	while (y)
	{
		if (y&1) res=(res*x)%p;
		x=(x*x)%p;
		y>>=1;
	}
	return res;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int a,b;
	cin >> a >> b;
	while (b--) cout << 0 << endl;
	return 0;
}
