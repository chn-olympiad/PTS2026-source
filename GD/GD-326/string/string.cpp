#include <iostream>
#include <string>
using namespace std;
#define int long long

const int N = 2e2 + 10;
char a[N];
int cid,t,n,k,p[N],ans[N];
int flag;

inline bool check(int l,int r)
{
	for(int i = l,j = 1;i <= r && j <= n;i ++,j ++)
	{
		if (p[i] < (a[j] - '0')) return 1;
		if (p[i] > (a[j] - '0')) return 0; 
	}
	return (r - l + 1 < n);
}

inline bool deng(int l,int r)
{
	for(int i = l,j = 1;i <= r && j <= n;i ++,j ++)
		if (p[i] != a[j] - '0') return 0;
	return 1;
}

inline void dfs(int step,int maxn)
{
	if (step > maxn)
	{
		int cnt = 0;
		bool flg = 0;
		for(int i = 1;i <= maxn - n + 1;i ++)
			if (deng(i,i + n - 1)) flg = 1;
		if (!flg) return; 
		for(int i = 1;i <= maxn && cnt <= k;i ++)
			for(int j = i;j <= maxn;j ++)
			{
				cnt += check(i,j);
				if (cnt > k) break;
			}
		if (cnt == k) flag = maxn;
		return ;
	}
	p[step] = 1;
	dfs(step + 1,maxn);
	if (flag) return ;
	p[step] = 0;
	dfs(step + 1,maxn);
	if (flag) return ;
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin >> cid >> t;
	while (t --)
	{
		flag = 0;
		cin >> n >> k;
		for(int i = 1;i <= n;i ++) cin >> a[i];
		for(int i = n;i <= 15;i ++)
		{
			dfs(1,i);
			if (flag) break;
		}
		if (!flag) cout << "Impossible" << endl;
		else
		{
			for(int i = 1;i <= flag;i ++) cout << p[i];
			cout << endl;
		}
	}
	return 0;
}












