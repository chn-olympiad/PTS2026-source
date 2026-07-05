#include<bits/stdc++.h>
using namespace std;
const int N = 2e3+10;
int c,_;
int n,k;
string s;
bool check1(string t)
{
	int l=t.size(),cnt=0;
	bool zt=0;
	t=' '+t;
	for(int i=1;i<=l;i++)
	{
		string tmp="";
		for(int j=i;j<=l;j++)
		{
			tmp+=t[j];
			if(tmp<s) cnt++;
			if(tmp==s) zt=1;
		}
	}
//	cerr<<cnt<<'\n';
//	if(t==" 101") cout<<cnt<<' '<<zt<<'\n';
	return cnt==k&&zt;
}
bool flag=0;
string ans;
void dfs(int l,string t,int len)
{
	if(len+1==l)
	{
//		cout<<t<<'\n';
		if(check1(t)) flag=1,ans=t;
		return;
	}
	else
	{
		dfs(l+1,t+'0',len);
		if(flag) return;
		dfs(l+1,t+'1',len);
	}
}
void sub1()
{
	flag=0;
	for(int i=1;i<=15;i++)
	{
		dfs(1,"",i);
		if(flag)
		{
			cout<<ans<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
int dp[N][N],g[N][N];
void sub2()
{
	k-=n*(n+1)/2-1;
	if(k<0) 
	{
		cout<<"Impossible\n";
		return;
	}
	int kk=k;
	for(int i=0;i<=kk;i++)
	{
		for(int j=0;j<n;j++)
		{
			dp[i][j]=1e9;
		}
	}
	dp[0][n-1]=0;
	for(int i=1;i<=kk;i++)
	{
		for(int j=1;j<=n-1;j++)
		{
			if(i>=j)
			{
				dp[i][j]=min(dp[i][j],dp[i-j][j-1]+1);
				g[i][j]=j-1;
			}	
		}
		if(i>=n-1)
		{
			if(dp[i][n-1]>dp[i-(n-1)][n-1]+1) g[i][n-1]=n-1;
			dp[i][n-1]=min(dp[i][n-1],dp[i-(n-1)][n-1]+1);
			
		}
		for(int j=1;j<n;j++)
		{
			if(dp[i][j]+1<dp[i][0]) g[i][0]=j;
			dp[i][0]=min(dp[i][j]+1,dp[i][0]);
			
		}
	}
	int res=1e9;
	int posx=kk,posy=0;
	for(int i=0;i<n;i++)
		if(dp[kk][i]<res)
			posy=i,res=dp[kk][i];
	stack<char> st;
	while(posx)
	{
		
		int l=g[posx][posy];
//		cerr<<l<<' ';
		if(l<posy) st.push('0'),posx-=l+1;
		else if(l==posy) st.push('0'),posx-=l;
		else st.push('1');
		posy=l;
	}
//	cerr<<'\n';
	cout<<s;
	while(st.size())
		cout<<st.top(),st.pop();
	cout<<'\n';
}
void solve()
{
	cin>>n>>k>>s;ans="";
	if(c>=1&&c<=3) sub1();
	if(c>=4&&c<=6) sub2();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>_;
	while(_--) solve(); 
	return 0;
}
/*



*/
