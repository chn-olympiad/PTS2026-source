#include<bits/stdc++.h>
using namespace std;
const int N = 300;
int c,t,n,k;
char s[N];//w
int biao[90] = {0,1,3,6,10,15,21,28,36,45,55,66,78,91,105,120,136,153,171,190,210,231,253,276,300,325,351,378,406,435,465,496,528,561,595,630,666,703,741,780,820,861,903,946,990,1035,1081,1128,1176,1225,1275,1326,1378,1431,1485,1540,1596,1653,1711,1770,1830,1891,1953,2016,2080,2145,2211,2278,2346,2415,2485,2556,2628,2701,2775,2850,2926,3003,3081,3160,3240};
int v[1000];
int w[1000];
int f[3000];
int from[3000]; //going k
vector<int> his;
void bagbag(int cnt)
{
	memset(f,0x3f,sizeof(f));
	f[0] = 0;
	int mm = k;
	for(int kk = 1;kk <= k;kk++)
	{
		for(int i = 1;i <= cnt;i++)
		{
			if(kk-w[i] >= 0)
			{
				if(f[kk-w[i]]+v[i] < f[kk])
				{
					f[kk] = f[kk-w[i]]+v[i];
					from[kk] = i;
				}
			}	
		}
	}
	while(mm > 0)
	{
		his.push_back(from[mm]);
		mm -= w[from[mm]];
	}
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin >> c >> t;
	while(t--)
	{
		his.clear();
		cin >> n >> k;
		for(int i = 1;i <= n;i++)
		{
			cin >> s[i];
		}
		if(4 <= c && c <= 6)
		{
			int num = 0;
			for(int i = 1;i < n;i++)
			{
				num += n-i+1;
			}
//			cout << 1;
			if(num > k)
			{
				cout << "Impossible" << '\n';
				continue;
			}
			//+n-1
//			cout << 1;
			int cnt = 1;
			for(cnt = 1;cnt < n;cnt++)
			{
				w[cnt] = biao[cnt];
				v[cnt] = cnt+1;
			}
			while(w[cnt-1] <= k)
			{
				w[cnt] = w[cnt-1]+(n-1);
				v[cnt] = cnt+1;
				cnt++;
			}
//			for(int i = 1;i <= cnt;i++) cout << v[i] << ' ' << w[i] << '\n';
			bagbag(cnt);
			for(int i = (int)his.size()-1;i >= 0;i--)
			{
//				cout << his[i] << ' ';
				for(int j = 1;j <= his[i];j++) cout << 0;
				if(i != 0) cout << 1;
			}
			cout << '\n';
		}
		if(7 <= c && c <= 9)
		{
			int numm = 0;
			for(int i = 1;i < n;i++)
			{
				numm += n-i+1;
			}
//			cout << 1;
			if(numm > k)
			{
				cout << "Impossible" << '\n';
				continue;
			}
			int cntt = 0;
			while(biao[cntt]-1 < k)
			{
				cntt++;
			}
//			cout << biao[cntt] << '\n';
			int zmjjkk = biao[cntt] - k;
			int num = 0;
			int xi=-1,yi=-1;
			for(int i = 0;i <= cntt-n;i++)//add1
			{
				num = biao[i];
				if(num == zmjjkk)
				{
					xi = i;
					yi = 0;
					break;
				}
				for(int j = 1;j <= cntt-n-i;j++)//move1
				{
					if(num+j*(i+1) == zmjjkk)
					{
						xi = i;
						yi = j;
						break;
					}
				}
				if(xi >= 0 && yi >= 0) break;
			}
			for(int i = 1;i <= cntt-n-xi-yi;i++)
			{
				cout << 0;
			}
			for(int i = 1;i <= n+xi;i++)
			{
				cout << 1;
			}
			for(int i = 1;i <= yi;i++)
			{
				cout << 0;
			}
			cout << '\n';
		}
	}
	return 0;
}

