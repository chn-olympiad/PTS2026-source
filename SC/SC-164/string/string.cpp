#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second

using namespace std;
const int N=3e3+10;

int n,k,la[N][2],dp[N][2]; string s;
queue<string> q;

inline bool cr(string nw)
{
	int m=nw.size()-1,fl=0; if(m<n) return 0;
	for(int i=0;i<=m;++i)
		if(nw.substr(i,n)==s) fl=1;
	if(!fl) return 0; fl=0;
	for(int i=0;i<=m;++i)
		for(int j=1;i+j-1<=m;++j)
			if(nw.substr(i,j)<s) ++fl;
	return fl==k;
}

inline int ge(int x)
{
	if(x>=n) return (n-1)*(x+x-n+2)/2;
	return x*(x+1)/2;
}

inline void dfs(int x,int y)
{
	if(!x) return;
	if(la[x][y]<100000)
	{
		for(int i=1;i<=la[x][y];++i) cout<<"0";
		if(x-ge(la[x][y])) cout<<"1"; dfs(x-ge(la[x][y]),0); 
	}
	else
	{
		la[x][y]-=100000;
		for(int i=1;i<=la[x][y];++i) cout<<"0";
		if(x-ge(la[x][y])) cout<<"1"; dfs(x-ge(la[x][y]),1); 
	}
}

inline void solveB()
{
	memset(dp,0x3f,sizeof dp); dp[0][0]=0; int nw;
	for(int i=1;i<=k;++i)
		for(int j=1;ge(j)<=i;++j)
			if(j>=n)
			{
				nw=dp[i-ge(j)][0]+j+1;
				if(dp[i][1]>nw) dp[i][1]=nw,la[i][1]=j;
				nw=dp[i-ge(j)][1]+j+1;
				if(dp[i][1]>nw) dp[i][1]=nw,la[i][1]=j+100000;
			}
			else
			{
				nw=dp[i-ge(j)][0]+j+1;
				if(dp[i][0]>nw) dp[i][0]=nw,la[i][0]=j;
				nw=dp[i-ge(j)][1]+j+1;
				if(dp[i][1]>nw) dp[i][1]=nw,la[i][1]=j+100000;
			}
	if(dp[k][1]>=1e9) {cout<<"Impossible\n"; return;}
	dfs(k,1); cout<<"\n";
}

inline void solveA()
{
	while(!q.empty()) q.pop();
	q.push("0"); q.push("1");
	while(!q.empty())
	{
		string nw=q.front(); q.pop();
		if(nw.size()>15) {cout<<"Impossible\n"; return;}
		if(cr(nw)) {cout<<nw<<"\n"; return;}
		q.push(nw+'0'); q.push(nw+'1');
	}
}

inline void solve()
{
	cin>>n>>k>>s; int fl=1;
	for(auto a:s) if(a=='1') fl=0;
	if(fl) {solveB(); return;}
	else if(n<=15) solveA();
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c,t; cin>>c>>t;
	while(t--) solve();
	return 0;
}
//大概吧，