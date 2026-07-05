#include<bits/stdc++.h>
#define fi first
#define se second
#define MP make_pair
using namespace std;
const int N=205,M=2005;
int T,n,k,w[N],w2[N],bg[N],c[N],ID;
pair<int,int>dp[M][N][71][2];
char str[N];
string s[N],S,A;
void trans(pair<int,int>&x,pair<int,int>y)
{
	x=min(x,y);
}
void dfs(int x,int y,int z,int o)
{
	if(!y)
		return;
	int ux=dp[x][y][z][o].se/((n+2)*k*2),uy=dp[x][y][z][o].se/(2*k)%(n+2),uz=dp[x][y][z][o].se/2%k,uo=dp[x][y][z][o].se&1;
	dfs(ux,uy,uz,uo);
	for(int i=bg[uy];i<s[y].size();i++)
		A.push_back(s[y][i]);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&ID,&T);
	while(T--)
	{
		scanf("%d%d%s",&n,&k,str);
		s[n+1]=S=str;
		if(ID<=3)
		  {
		  int fl=0;
		  for(int i=1;i<=15;i++)
		  {
		  for(int j=0;j<(1<<i)&&!fl;j++)
		  {
		  int cnt=0;
		  for(int x=0;x<i;x++)
		  {
		  string T;
		  for(int y=x;y<i;y++)
		  {
		  T.push_back(j>>y&1? '1':'0');
		  if(T<S)
		  ++cnt;
		  }
		  }
		  if(cnt==k)
		  {
		  fl=1;
		  for(int x=0;x<i;x++)
		  putchar((j>>x&1)|48);
		  puts("");
		  }
		  }
		  }
		  if(!fl)
		  puts("Impossible");
		  continue;
		  }
		s[0]="";
		for(int i=1;i<=n;i++)
		{
			s[i]=s[n+1].substr(0,i);
			s[i].back()^=1;
		}
		memset(dp,0x7f,sizeof(dp));
		for(int i=1;i<=n+1;i++)
		{
			bg[i]=0;
			for(int j=s[i].size()-1;j;--j)
			{
				if(s[i].substr(s[i].size()-j,j)==S.substr(0,j))
				{
					bg[i]=j;
					break;
				}
			}
			w[i]=w2[i]=c[i]=0;
			for(int x=0;x<s[i].size()-bg[i];x++)
			{
				int u=0;
				while(u<S.size()&&S[u]==s[i][x+u])
					++u;
				if(u!=S.size()&&S[u]=='1')
					++c[i],w[i]+=s[i].size()-x;
				else
					w[i]+=min(u,n-1);
			}
			for(int x=s[i].size()-bg[i];x<s[i].size();x++)
			{
				int u=0;
				while(x+u<s[i].size()&&u<S.size()&&S[u]==s[i][x+u])
					++u;
				if(u!=S.size()&&S[u]=='1')
					w2[i]+=s[i].size()-x;
				else
					w2[i]+=min(u,(int)S.size()-1);
			}
			//printf("%d %d %d %d %d\n",i,w[i],w2[i],c[i],bg[i]);
		}
		dp[0][0][0][0]=MP(0,0);
		int M=1;
		while(M*(M+1)/2<=k)
			++M;
		for(int i=0;i<=k;i++)
		{
			for(int j=0;j<=n+1;j++)
			{
				for(int o:{0,1})
				{
					for(int z=0;z<M;z++)
					{
						if(dp[i][j][z][o].fi>=1000000000)
							continue;
						for(int x=bg[j]+1;x<=n+1&&(min(x,n)-bg[j])*z<=k;x++)
						{
							if(i+w[x]+(min(x,n)-bg[j])*z<=k)
								trans(dp[i+w[x]+(min(x,n)-bg[j])*z][x][z+c[x]][o||x==n+1],MP(min(x,n)-bg[j]+dp[i][j][z][o].fi,i*(n+2)*k*2+j*2*k+z*2+o));
						}
					}
				}
			}
		}
		int mn=2e9;
		for(int j=0;j<=n+1;j++)
			for(int z=0;z<M;z++)
				if(w2[j]<=k)
					mn=min(mn,dp[k-w2[j]][j][z][1].fi);
		if(mn>=1000000000)
		{
			puts("Impossible");
			continue;
		}
		A.clear();
		for(int j=0;j<=n+1;j++)
			for(int z=0;z<M&&A.empty();z++)
				if(w2[j]<=k&&dp[k-w2[j]][j][z][1].fi==mn)
					dfs(k-w2[j],j,z,1);
		for(auto i:A)
			putchar(i);
		puts("");
		int cnt=0;
		for(int i=0;i<A.size();i++)
		{
			string B;
			for(int j=i;j<A.size();j++)
				B.push_back(A[j]),cnt+=B<S;
		}
		assert(cnt==k);

	}
}
