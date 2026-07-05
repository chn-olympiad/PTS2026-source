#include<bits/stdc++.h>
using namespace std;
const int N = 500;
int gl[N + 5][N + 5],gr[N + 5][N + 5];
void init(int n)
{
	gr[1][0] = 3;
	gr[0][2] = 1;
	gl[0][1] = 3;
	gl[2][0] = 2;
	for(int s = 3;s <= n;s++)
		for(int l = 0;l <= n;l++)
		{
			int r = s - l;
			if(r >= 2&&gl[l + 1][r - 2])
				gl[l][r] = 1;
			if(l >= 2&&gl[l - 2][r + 1])
				gl[l][r] = 2;
			if(r >= 2&&gr[l + 1][r - 2])
				gr[l][r] = 1;
			if(l >= 2&&gr[l - 2][r + 1])
				gr[l][r] = 2;
		}
}
int dp[N + 5][N + 5][3];
int lstj[N + 5][N + 5][3],lsto[N + 5][N + 5][3];
int n,a[N + 5],A[N + 5];
int m,b[N + 5];
void writer(int x,int y,int O)
{
	while(x != 1||y != 0)
	{
//		cout<<x<<" "<<y<<" ";
		cout<<(gr[x][y] ^ O)<<" ";
//		cout<<"\n";
		if(gr[x][y] == 2)x -= 2,y += 1;
		else x += 1,y -= 2;
	}
}
void writel(int x,int y,int O)
{
	while(x != 2||y != 0)
	{
//		cout<<x<<" "<<y<<" ";
		cout<<(gl[x][y] ^ O)<<" ";
//		cout<<"\n";
		if(gl[x][y] == 2)x -= 2,y += 1;
		else x += 1,y -= 2;
	}
}
int ga(int l,int r)
{
	return A[r] ^ A[l - 1];
}
int calc(int O)
{
	for(int i = n + 1;i <= n + n;i++)a[i] = a[i - n];
	for(int i = 0;i <= n + n;i++)A[i] = A[i - 1] ^ a[i];
	for(int st = 1;st <= n + 1;st++)//{st,...,st + n - 1}
	{
		for(int t = 0;t <= m;t++)
		for(int i = 1;i <= n + n;i++)
		for(int o = 0;o <= 2;o++)
		{
			dp[t][i][o] = 0;
			lstj[t][i][o] = 0;
			lsto[t][i][o] = 0;
		}
		dp[0][st - 1][0] = 1;
		for(int t = 1;t <= m;t++)
		for(int i = st - 1;i < st + n;i++)
		for(int j = i + 1;j < st + n;j++)
		if(ga(i + 1,j) == b[t])
		{
			int sl = 0,sr = j - i;
			if(i <= n&&j >= n + 1)
			{
				sr = j - n,sl = n - i;
				if(j != i + 1&&gr[sl][sr])
				{
					if(dp[t - 1][i][1])
					{
						dp[t][j][2] = 1;
						lstj[t][j][2] = i;
						lsto[t][j][2] = 1;
					}
					if(dp[t - 1][i][0])
					{
						dp[t][j][2] = 1;
						lstj[t][j][2] = i;
						lsto[t][j][2] = 0;
					}
				}
			}
			else if(i > n)
			{
				if(j != i + 1&&gr[sl][sr])
				{
					if(dp[t - 1][i][2])
					{
						dp[t][j][2] = 1;
						lstj[t][j][2] = i;
						lsto[t][j][2] = 2;
					}
				}
			}
			else
			{
				if(j != i + 1&&gl[sl][sr])
				{
					if(dp[t - 1][i][0])
					{
						dp[t][j][0] = 1;
						lstj[t][j][0] = i;
						lsto[t][j][0] = 0;
					}
				}
				if(j == i + 1)
				{
					if(dp[t - 1][i][1])
					{
						dp[t][j][1] = 1;
						lstj[t][j][1] = i;
						lsto[t][j][1] = 1;
					}
					if(dp[t - 1][i][0])
					{
						dp[t][j][1] = 1;
						lstj[t][j][1] = i;
						lsto[t][j][1] = 0;
					}
				}
			}
		}
		for(int _o = 0;_o <= 2;_o++)
		if(dp[m][st + n - 1][_o]&&(st == 1||_o == 2))
		{
			vector <int> vl,vr;
			int sl = 0,sr = 0;
			int nowk = m,nowi = st + n - 1,nowo = _o;
			while(nowk)
			{
				int ni = lstj[nowk][nowi][nowo];
				int no = lsto[nowk][nowi][nowo];
				if(ni >= n + 1)vl.push_back(nowi - ni);
				else if(nowi <= n)vr.push_back(nowi - ni);
				else sr = nowi - n,sl = n - ni;
				nowk--;
				nowi = ni;
				nowo = no;
			}
			reverse(vl.begin(),vl.end());
			cout<<"Yes\n";
			if(st != 1)writer(sl,sr,O);
			else reverse(vr.begin(),vr.end());
			for(auto now : vl)
				if(now != 1)writer(0,now,O);
			for(auto now : vr)
				if(now != 1)writel(0,now,O);
			for(auto now : vr)
				if(now != 1)cout<<(2 ^ O)<<" ";
			cout<<"\n";
			return 1;
		}
	}
	return 0;
}
void solve()
{
	cin>>n>>m;
	for(int i = 1;i <= n;i++)cin>>a[i];
	for(int i = 1;i <= m;i++)cin>>b[i];
	if(n == m)
	{
		for(int i = 1;i <= m;i++)
			if(a[i] != b[i])
			{
				cout<<"No\n";
				return;
			}
		cout<<"Yes\n\n";
		return;
	}
	if(calc(0))return;
	reverse(a + 1,a + n + 1);
	reverse(b + 1,b + m + 1);
	if(calc(3))return;
	cout<<"No\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,t;
	init(N);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>id>>t;
//	t = 162;
	while(t--)solve();
}
/*
0 2
2 2
1 2
1 2
3 2
3 4 2
6 3
*/