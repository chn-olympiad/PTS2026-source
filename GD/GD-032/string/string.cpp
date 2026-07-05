#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using PII=pair<int,int>;
using VI=vector<int>;
#define PB emplace_back
#define PPB pop_back
#define ALL(x) x.begin(),x.end()
#define MP make_pair
#define fi first
#define se second
#define endl '\n'

struct SOL_75
{
	static const int N=51,Z=N*N/2,M=2003,L=M+N;
	int n,k;
	string S;

	int nx[Z][2],fail[Z],tot;
	string str[Z];
	int lcp[Z]; bool sml[Z];

	bitset<M> dp[L][Z][2];
	SOL_75(){memset(nx,0,sizeof(nx));}
	
	void solve()
	{
		cin>>n>>k>>S;

		str[tot=1]="";
		for(int i=0;i<n;i++)
		{
			int cur=1;
			for(int j=i;~j;j--)
			{
				int &cnx=nx[cur][S[j]-'0'];
				if(!cnx)str[cnx=++tot]=S[j]+str[cur];
				cur=cnx;
			}
		}
		int whl=1;
		for(int i=n-1;~i;i--)whl=nx[whl][S[i]-'0'];
		for(int i=1;i<=tot;i++)
		{
			for(lcp[i]=0;lcp[i]<str[i].size()&&str[i][lcp[i]]==S[lcp[i]];lcp[i]++);
			sml[i]=lcp[i]<n&&S[lcp[i]]=='1';
		}
		queue<int> q;
		fail[1]=1;
		for(int i=0;i<2;i++)
			if(nx[1][i])q.push(nx[1][i]),fail[nx[1][i]]=1;
			else nx[1][i]=1;
		while(!q.empty())
		{
			int x=q.front();q.pop();
			for(int i=0;i<2;i++)
				if(nx[x][i])q.push(nx[x][i]),fail[nx[x][i]]=nx[fail[x]][i];
				else nx[x][i]=nx[fail[x]][i];
			//cerr<<x<<" "<<fail[x]<<" "<<nx[x][0]<<" "<<nx[x][1]<<endl;
		}
	
		dp[0][1][0]=1;	
		string ans="Impossible";
		for(int i=0;i<=k+n;i++)
		{
			for(int j=1;j<=tot;j++)
			{
				if(dp[i][j][1][k])
				{
					//cerr<<i<<endl;
					ans="";
					int ck=k,cl=1;
					while(i)
					{
						//cerr<<i<<" "<<str[j]<<" "<<ck<<" "<<cl<<endl;
						for(int l=1;l<=tot;l++)
							for(int o=0;o<2;o++)
								for(int p=0;p<2;p++)
								{
									int cnj=nx[l][p];
									if(cnj==j&&cl==(o||j==whl)&&dp[i-1][l][o][ck-(sml[j]?i:min(n-1,lcp[j]))])
									{
										ans+=p+'0';
										ck-=sml[j]?i:min(n-1,lcp[j]);
										i--;
										j=l;
										cl=o;
										goto NXL;
									}
								}
						NXL:;
					}
					goto ANS;
				}
				for(int l=0;l<2;l++)
					for(int o=0;o<2;o++)
					{
						int nj=nx[j][o];
						dp[i+1][nj][l||nj==whl]|=dp[i][j][l]<<(sml[nj]?i+1:min(n-1,lcp[nj]));
					}
			}
		}
		ANS:cout<<ans<<endl;

		memset(nx,0,sizeof(nx));
		for(int i=0;i<=(ans=="Impossible"?k+n+1:ans.size()+1);i++)
			for(int j=1;j<=tot;j++)
				for(int l=0;l<2;l++)dp[i][j][l].reset();
	}
};
void sol_75(int _)
{
	SOL_75 sol;
	while(_--)sol.solve();
}

struct NONSENSE_90
{
	static const int N=151,Z=N*N/2,M=2003,L=350;
	int n,k;
	string S;

	int nx[Z][2],fail[Z],tot;
	string str[Z];
	int lcp[Z]; bool sml[Z];

	bitset<M> dp[L][Z][2];
	NONSENSE_90(){memset(nx,0,sizeof(nx));}

	int _dp[M][2];
	
	void solve()
	{
		cin>>n>>k>>S;

		if(S.find('1')==-1)
		{
			memset(_dp,0x3f,sizeof(_dp));
			_dp[0][0]=0;
			for(int i=0;i<k;i++)
				for(int l=0;l<2;l++)
					for(int j=1;;j++)
					{
						int ls=max(1,j-n+2);
						int nx=i+(j+ls)*(j-ls+1)/2;
						if(nx>k)break;
						_dp[nx][l||j>=n]=min(_dp[nx][l||j>=n],_dp[i][l]+j+1);
					}
			if(_dp[k][1]>1e9)cout<<"Impossible\n";
			else
			{
				for(int i=k,l=1;i;)
				{
					for(int j=1;;j++)
						for(int o=0;o<2;o++)
						{
							int ls=max(1,j-n+2);
							int pr=i-(j+ls)*(j-ls+1)/2;

							if(pr>=0&&_dp[pr][o]+j+1==_dp[i][l]&&l==(o||j>n))
							{
								cout<<string(j,'0');
								if(pr)cout<<"1";
								i=pr,l=o;
								goto END;
							}
						}
					END:;
				}
				cout<<endl;
			}
			return;
		}

		str[tot=1]="";
		for(int i=0;i<n;i++)
		{
			int cur=1;
			for(int j=i;~j;j--)
			{
				int &cnx=nx[cur][S[j]-'0'];
				if(!cnx)str[cnx=++tot]=S[j]+str[cur];
				cur=cnx;
			}
		}
		int whl=1;
		for(int i=n-1;~i;i--)whl=nx[whl][S[i]-'0'];
		for(int i=1;i<=tot;i++)
		{
			for(lcp[i]=0;lcp[i]<str[i].size()&&str[i][lcp[i]]==S[lcp[i]];lcp[i]++);
			sml[i]=lcp[i]<n&&S[lcp[i]]=='1';
		}
		queue<int> q;
		fail[1]=1;
		for(int i=0;i<2;i++)
			if(nx[1][i])q.push(nx[1][i]),fail[nx[1][i]]=1;
			else nx[1][i]=1;
		while(!q.empty())
		{
			int x=q.front();q.pop();
			for(int i=0;i<2;i++)
				if(nx[x][i])q.push(nx[x][i]),fail[nx[x][i]]=nx[fail[x]][i];
				else nx[x][i]=nx[fail[x]][i];
			//cerr<<x<<" "<<fail[x]<<" "<<nx[x][0]<<" "<<nx[x][1]<<endl;
		}
	
		dp[0][1][0]=1;	
		string ans="Impossible";
		for(int i=0;i<L-1;i++)
		{
			for(int j=1;j<=tot;j++)
			{
				if(dp[i][j][1][k])
				{
					//cerr<<i<<endl;
					ans="";
					int ck=k,cl=1;
					while(i)
					{
						//cerr<<i<<" "<<str[j]<<" "<<ck<<" "<<cl<<endl;
						for(int l=1;l<=tot;l++)
							for(int o=0;o<2;o++)
								for(int p=0;p<2;p++)
								{
									int cnj=nx[l][p];
									if(cnj==j&&cl==(o||j==whl)&&dp[i-1][l][o][ck-(sml[j]?i:min(n-1,lcp[j]))])
									{
										ans+=p+'0';
										ck-=sml[j]?i:min(n-1,lcp[j]);
										i--;
										j=l;
										cl=o;
										goto NXL;
									}
								}
						NXL:;
					}
					goto ANS;
				}
				for(int l=0;l<2;l++)
					for(int o=0;o<2;o++)
					{
						int nj=nx[j][o];
						dp[i+1][nj][l||nj==whl]|=dp[i][j][l]<<(sml[nj]?i+1:min(n-1,lcp[nj]));
					}
			}
		}
		ANS:cout<<ans<<endl<<flush;

		memset(nx,0,sizeof(nx));
		for(int i=0;i<=(ans=="Impossible"?L-1:ans.size()+1);i++)
			for(int j=1;j<=tot;j++)
				for(int l=0;l<2;l++)dp[i][j][l].reset();
	}
};
void nonsense_90(int _)
{
	NONSENSE_90 sol;
	while(_--)sol.solve();
}

int main()
{
#ifndef LOCAL
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
#endif
	ios::sync_with_stdio(0),cin.tie(0);

	int SUB,_; cin>>SUB>>_;

	if(SUB<=15)sol_75(_);
	else if(SUB<=18)nonsense_90(_);

	return 0;
}