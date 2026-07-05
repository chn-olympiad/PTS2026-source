#include<bits/stdc++.h>
using namespace std;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, T;
	cin >> c >> T;
	while(T--)
	{
		int n, k;
		cin >> n >> k;
		string s;
		cin >> s;
		if(4<=c && c<=6)
		{
			if((2+n)*(n-1)/2>k)
			{
				cout << "Impossible\n";
				continue;
			}
			vector<pair<int,int> > sz;//first is v, second is w
			int sum=0;
			for(int i=1;i<n;i++)
			{
				sum+=i;
				sz.push_back({i,sum});
			}
			for(int i=0;;i++)
			{
				sum+=(n-1);
				if(sum>k)
				{
					break;
				}
				sz.push_back({n+i,sum});
			}
			vector<pair<int,int> > dp(k+5,{0,0x3f3f3f3f});//first is this W, second is len_min
			dp[0]={0,-1};
			for(int i=0;i<(int)sz.size();i++)
			{
				int v=sz[i].first, w=sz[i].second;
				if(v<=n)
				{
					for(int j=w;j<=k;j++)
					{
						if(dp[j].second>dp[j-w].second+v+1)
						{
							dp[j].first=i;
							dp[j].second=dp[j-w].second+v+1;
						}
					}
				}
				else
				{
					for(int j=k;j>=w;j--)
					{
						if(dp[j].second>dp[j-w].second+v+1)
						{
							dp[j].first=i;
							dp[j].second=dp[j-w].second+v+1;
						}
					}
				}
			}
			if(dp[k].second==0x3f3f3f3f)
			{
				cout << "Impossible\n";
				continue;
			}
			int id=k;
			for(;;)
			{
				cout << string(sz[dp[id].first].first,'0');
				id-=sz[dp[id].first].second;
				if(id==0) break;
				else cout << "1";
			}
			cout << "\n";
		}
	}
	return 0;
}
/*

*/
