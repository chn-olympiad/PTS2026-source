#include<bits/stdc++.h>
using namespace std;
#define int long long

inline int read()
{
	int x=0,r=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') r=-1;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*r;
}

inline string read1()
{
	string re="";
	char ch=getchar();
	while(!isdigit(ch))
	{
		ch=getchar();
	}
	while(isdigit(ch))
	{
		re+=ch;
		ch=getchar();
	}
	return re;
}

const int mo=998244353;

int n,k;
int NUM;

string ans;
string a;

void work1()
{
	ans="Impossible";
	for(int l=1;l<=15;l++)
	{
		for(int i=0;i<(1<<l);i++)
		{
			string rel="";
			for(int j=0;j<l;j++)
			{
				if(i>>j&1) rel+="1";
				else rel+='0';
			}
			//cout<<rel<<endl;
			int fl=0;
			for(int j=0;j+a.length()-1<l;j++)
			{
				int tl=1;
				for(int m=0;m<a.length();m++)
				{
					if(a[m]!=rel[j+m])
					{
						tl=0;
						break;
					}
				}
				if(tl)
				{
					fl=1;
					break;
				}
			}
			if(!fl) continue;
			int cnt=0;
			for(int d=0;d<l;d++)
			{
				string p="";
				for(int j=d;j<l;j++)
				{
					p+=rel[j];
					if(p<a) cnt++;
					if(p>=a) break;
				}
				
			}
			if(cnt==k)
			{
				ans=rel;
				break;
			}
		}
		if(ans!="Impossible") break;
	}
	cout<<ans<<endl;
}

int dp[205][3005];
pair<int,int> pre[205][3005];
vector<pair<int,int> > u;

void output(int x,int y)
{
	if(x==0&&y==n*(n+1)/2-1) return;
	output(pre[x][y].first,pre[x][y].second);
	if(pre[x][y].second<y)
	{
		if(x==1)
		{
			cout<<'0';
			return;
		}
		cout<<'1';
		for(int i=1;i<=(n-x+1);i++) cout<<'0';
		return;
	}
	return;
}

void work2()
{
	memset(dp,0x3f,sizeof(dp));
	u.clear();
	u.push_back(make_pair(n-1,1));
	for(int i=n-1;i>=1;i--)
	{
		u.push_back(make_pair(i*(i+1)/2,i+1));
	}
	dp[0][n*(n+1)/2-1]=0;
	for(int i=1;i<=u.size();i++)
	{
		int d=u[i-1].first;
		int l=u[i-1].second;
		for(int j=0;j<=k;j++)
		{
			if(dp[i][j]>dp[i-1][j]+0)
			{
				pre[i][j]=make_pair(i-1,j);
				dp[i][j]=dp[i-1][j];
			}
			if(j>=d&&dp[i][j]>dp[i-1][j-d]+l)
			{
				pre[i][j]=make_pair(i-1,j-d);
				dp[i][j]=dp[i-1][j-d]+l;
			}
			if(j>=d&&dp[i][j]>dp[i][j-d]+l)
			{
				pre[i][j]=make_pair(i,j-d);
				dp[i][j]=dp[i][j-d]+l;
			}
			//cout<<i<<' '<<j<<' '<<dp[i][j]<<endl;
		}
	}
	if(dp[u.size()][k]>1e9)
	{
		cout<<"Impossible\n";
		return;
	}
	cout<<a;
	output(u.size(),k);
	cout<<endl;
}

void work()
{
	n=read();
	k=read();
	a=read1();
	if(NUM<=3) work1();
	else if(NUM<=6) work2();
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	NUM=read();
	int T=1;
	T=read();
	while(T--) work();
}
