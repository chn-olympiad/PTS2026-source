#include <bits/stdc++.h>
//#define int long long
#define loop(a,b) for (int a = 1 ; a <= b ; ++a)
#define lop(a,c,b)for (int a = c ; a <= b ; ++a)
using namespace std;
int a[305],b[305];
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int TT,T;
	cin >> TT >> T;
	while (T--)
	{
		int n,m,s1=0,s2=0;
		cin >> n >> m;
		loop(i,n) cin >> a[i],s1^=a[i];
		loop(i,m) cin >> b[i],s2^=b[i];
		if (s1!=s2) {
		cout << "No" << endl;continue;}
		cout << "Yes" << endl;
		loop(i,n-m) cout << "1 ";
		cout << endl;
	}
	return 0;
}

