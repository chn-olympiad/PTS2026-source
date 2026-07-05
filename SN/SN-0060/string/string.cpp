#include<bits/stdc++.h>

using namespace std;

#define N 5005

int n, K, a[N], b[N];

signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, t;
	cin >> c >> t;
	while(t--)
	{
		cin >> n >> K;
		char ch;
		for(int i = 1; i <= n; i++)cin >> ch, a[i] = ch - '0';
		bool ff = 0;
		for(int len = 1; len <= 15; len++)
		{
			if(ff)break;
			for(int sta = 0; sta < (1 << len); sta++)
			{
				for(int i = 1; i <= len; i++)b[i] = (sta >> i - 1 & 1);
				int cnt = 0;
				for(int i = 1; i <= len; i++)
					for(int j = i; j <= len; j++)
					{
						int flag = 0;
						for(int k = 1; k <= min(j - i + 1, n); k++)
							if(a[k] < b[i + k - 1])
							{
								flag = -1;
								break;
							}
							else if(a[k] > b[i + k - 1])
							{
								flag = 1;
								break;
							}
						if(flag > 0)cnt += flag;
						else if(flag == 0 && j - i + 1 < n)cnt++;
					}
				
				if(cnt == K)
				{
					for(int i = 1; i <= len; i++)cout << b[i];
					cout << "\n"; ff = 1;
					break;
				}
		 	}
		} 
		if(!ff)cout << "Impossible\n";
	}
	return 0;
}
