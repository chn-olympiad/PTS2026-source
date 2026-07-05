#include<bits/stdc++.h>
#define int long long
#define ull unsigned long long
#define c(x) cerr<<#x<<" "<<x<<endl;
#define lowbit(x) (x&-x)
using namespace std;
const int mod=998244353;
const int N=5010;

int qpow(int a,int b)
{
	int res=1;
	for(;b;b>>=1)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod;	
	}	
	return res;
} 
int inv(int x)
{
	return qpow(x,mod-2);
}
void amod(int &a,int b)
{
	a+=b;
	if(a<0) a+=mod;
	if(a>mod) a-=mod;
}
int p[N][N],g[N][N],g1[N][N],sg[N][N];
vector<int> q[N];
int c,t,idx;
int n;
int siz[N],dfn[N],dep[N];
int ans[N],iv[N];

void solve()
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int a,b;
		cin>>a>>b;
	}
	cout<<0<<endl;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		solve();
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
