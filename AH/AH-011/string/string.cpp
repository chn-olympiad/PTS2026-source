#include <bits/stdc++.h>
using namespace std;
vector<string> q1,q2,q3;
const string empty="";
bool ok(string t,string s,int k)
{
	if(s.find(t)==-1) return false;
	for(int i=0;i<s.size();i++)
		for(int j=i;j<s.size();j++)
			if(s.substr(i,j-i+1)<t) k--;
	if(!k) return true;
	return false;
}
string check(string t,int k)
{
	for(vector<string>::iterator s=q3.begin();s!=q3.end();s++)
		if(ok(t,(*s),k)) return (*s);
	return "Impossible";
}
int dp[2012][2012],to[2012][2012],cc[2012];
string zeros(int n,int k)
{
	memset(dp,0x3f,sizeof dp);
	memset(to,0,sizeof to);
	memset(cc,0,sizeof cc);
	dp[0][0]=0;
	for(int i=2;i<=2000;i++)
		cc[i]=cc[i-1]+min(i-1,n-1);
	for(int i=2;i<=2000;i++)
		for(int j=0;j<=2000-cc[i];j++)
		{
			if(dp[j+cc[i]][0]>dp[j][0]+i)
			{
				dp[j+cc[i]][0]=dp[j][0]+i;
				to[j+cc[i]][0]=i;
			}
			if(dp[j+cc[i]][1]>dp[j][1]+i)
			{
				dp[j+cc[i]][1]=dp[j][1]+i;
				to[j+cc[i]][1]=i;
			}
			if(i<n+1) continue;
			if(dp[j+cc[i]][1]>dp[j][0]+i)
			{
				dp[j+cc[i]][1]=dp[j][0]+i;
				to[j+cc[i]][1]=i+10000;
			}
		}
	if(dp[k][1]==0x3f3f3f3f) return "Impossible";
	string ans="";
	int q=k+10000;
	while(q)
	{
		ans+="1";
		for(int i=1;i<=to[q%10000][q/10000]%10000-1;i++)
			ans+="0";
		q-=to[q%10000][q/10000]/10000*10000+cc[to[q%10000][q/10000]%10000];
	}
	ans.erase(0,1);
	return ans;
}
int dps[2012][212][212][2];
string ones(int n,int w)
{
	memset(dps,-1,sizeof dps);
	dps[0][0][0][0]=0;
	for(int i=0;i<=w;i++)
		for(int j=0;j<=200;j++)
			for(int k=0;k<=j;k++)
				for(int l=1;l>=0;l--)
				{
					if(dps[i][j][k][l]==-1) continue;
					if(i+j+1<=w) dps[i+j+1][j+1][0][l]=((((((i<<8)+j)<<8)+k)<<1)+l)<<1;
					if(i+j+1<=w&&k<=n-2) dps[i+j+1][j+1][k+1][l|(k+1>=n)]=(((((((i<<8)+j)<<8)+k)<<1)+l)<<1)+1;
					if(i+n-1<=w&&k>=n-1) dps[i+n-1][j+1][k+1][l|(k+1>=n)]=(((((((i<<8)+j)<<8)+k)<<1)+l)<<1)+1;
				}
	for(int i=0;i<=200;i++)
		for(int j=0;j<=200;j++)
		{
			if(dps[w][i][j][1]==-1) continue;
			string ans="";
			int q=((((((w<<8)+i)<<8)+j)<<1)+1)<<1;
			while(q>=2)
			{
				q=dps[q>>18][(q-((q>>18)<<18))>>10][(q-((q>>10)<<10))>>2][(q-((q>>2)<<2))>>1];
				ans+=(char)((q&1)+'0');
			}
			return ans;
		}
	return "Impossible";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;
	cin>>C>>T;
	q1.push_back(empty);
	for(int i=1;i<=15;i++)
	{
		for(vector<string>::iterator s=q1.begin();s!=q1.end();s++)
		{
			q2.push_back("0"+(*s));
			q3.push_back("0"+(*s));
		}
		for(vector<string>::iterator s=q1.begin();s!=q1.end();s++)
		{
			q2.push_back("1"+(*s));
			q3.push_back("1"+(*s));
		}
		q1.clear();
		for(vector<string>::iterator s=q2.begin();s!=q2.end();s++)
			q1.push_back((*s));
		q2.clear();
	}
	while(T--)
	{
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
		if(C<=3)
		{
			cout<<check(s,k)<<endl;
			continue;
		}
		if(C<=6)
		{
			cout<<zeros(n,k)<<endl;
			continue;
		}
		if(C<=9)
		{
			cout<<ones(n,k)<<endl;
			continue;
		}
		cout<<"Impossible"<<endl;
	}
	return 0;
}
// 11:00 - 11:30, 15 points
// 11:30 - 11:50, 30 points
// 13:00 - 13:30, [30, 45] points

