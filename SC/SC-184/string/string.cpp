#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2026;
int n,k;
bool dp[N][N][55];//已经选择了i个数，还剩j个需要满足，已经连续了K个0了（k<=50）性质B 
bool check(bitset<20> x,int Y,int len)
{
	bitset<20>y(Y);
	int res=0;
	bool flag=false;
	for(int l=len-1;l>=0;l--)
	{
		for(int r=1;r<=n;r++)
		{
			int i=l-r+1,j=n-r;
			if(!x[j] && y[i])
			{
				break;
			}
			if(x[j] && !y[i])
			{
				res+=i+1;
				break;
			}
			if(r==n)
			{
				flag=true;
				continue;
			}
			res++;
		}
		if(res>k)return false;
	}
	return flag&&(res==k);
}
void solve()
{
	cin>>n>>k;
	string s;cin>>s;s='#'+s;
	bool flagB=true,flagC=true;
	for(int i=1;i<=n;i++)
	{
		if(s[i]=='1')flagB=false;
		else flagC=false; 
	}
	if(flagB)//特殊性质B 
	{
		if(k<(n+2)*(n-1)/2||n==1)
		{
			cout<<"Impossible\n";
			return ;
		}
		memset(dp,false,sizeof dp);
		dp[n][k-(n+2)*(n-1)/2][n]=1;
		int I=-1,J=-1,K=-1;
		for(int i=n;i<=k;i++)
		{
			for(int j=0;j<=k-(n+2)*(n-1)/2;j++)
			{
				for(int k=0;k<=n;k++)
				{
					if(dp[i][j][k]&&!j)
					{
						I=i,J=j,K=k;
						break;
					}
					if(!dp[i][j][k])continue;
					dp[i+1][j][0]=1;
					int ad;
					if(k==0)ad=1;
					else if(k>=n-1)ad=n-1;
					else ad=k+1;
					dp[i+1][j-ad][min(k+1,n)]=1;
				}
				if(I>0)break;
			}
			if(I>0)break;
		}
		if(I<0)
		{
			cout<<"Impossible\n";
			return ;
		}
		string res="";
		while(!(I==n && J==k-(n+2)*(n-1)/2 && K==n))
		{
			if(K==0)
			{
				bool flag=true;
				for(int k=0;k<=n;k++)
				{
					if(dp[I-1][J][k])
					{
						res='1'+res;
						I--;
						K=k;
						flag=false;
						break;
					}
				}
				if(flag)
				{
					cout<<I<<" "<<J<<" "<<K<<" ";
					cout<<"stok\n";
					exit(0);
				}
			}
			else
			{
				if(K==n)
				{
					res='0'+res;
					I--;
					J=J+n-1;
					if(!dp[I][J][K])K--;
				}
				else if(K==n-1)
				{
					res='0'+res;
					I--;
					J=J+n-1;
					K--;
				}
				else
				{
					res='0'+res;
					I--; 
					J=J+K;
					K--;
				}
			}
//			cout<<"once\n";
		}
		for(int i=1;i<=n;i++)cout<<s[i];
		cout<<res<<"\n"; 
		return ;
	}
//	if(flagC)//特殊性质C 
//	{
//		
//		return ;
//	}
	if(n<=15)//特殊性质A 
	{
		int inp=0;
		for(int i=1;i<=n;i++)
		{
			char op=s[i];
			inp*=2;inp+=op-'0';
		}
		bitset<20> itm(inp);
		for(int i=n;i<=15;i++)
		{
			for(int msk=0;msk<(1<<i);msk++)
			{
				if(check(itm,msk,i))
				{
					bitset<20>res(msk);
					for(int j=i-1;j>=0;j--)cout<<res[j];
					cout<<"\n";
					return ;
				}
			}
		}
		cout<<"Impossible\n";
		return ;
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int C,T;cin>>C>>T;
	while(T--)solve();	
	return 0;
}

/*
0 1
1 1
1
*/