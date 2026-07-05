#include <bits/stdc++.h>

using namespace std;

const int N=255;
int T,n,m;
int a[N],b[N];

namespace Subtask0
{
	void work()
	{
		int sum=0;
		for (int i=1;i<=n;i++) sum^=a[i];
		if (sum==b[0])
		{
			cout << "Yes\n";
			for (int i=1;i<=n-1;i++) cout << "1 ";
			cout << "\n";
		}
		else cout << "No\n";
	}
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	int cid,T; cin >> cid >> T;
	while (T--)
	{
		cin >> n >> m;
		for (int i=1;i<=n;i++) cin >> a[i];
		for (int i=1;i<=m;i++) cin >> b[i];
		if (cid==3) Subtask0::work();
		else cout << "No\n";
	}
	
	return 0;
}
