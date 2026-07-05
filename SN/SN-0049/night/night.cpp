//SN-0049 郑好 西北工业大学附属中学 
#include<iostream>
#include<deque>
#include<cstring>
using namespace std;

const int N=255;

int c,T,n,m,len,tp;
int a[N],b[N],dp[N][N][2],st[N];
pair<int,int> g[N][N][2];

bool check(int str)
{
	deque<int> q;
	for(int i=1;i<=n;i++)
		q.push_back(a[i]);
	for(int i=0;i<len;i++)
	{
		if((str>>i)&1)
		{
			int x=q.back();
			q.pop_back();
			int y=q.back();
			q.pop_back();
			q.push_front(x^y);
		}
		else
		{
			int x=q.front();
			q.pop_front();
			int y=q.front();
			q.pop_front();
			q.push_back(x^y);
		}
	}
	for(int i=1;i<=m;i++)
	{
		if(q.front()!=b[i])
			return 0;
		q.pop_front();
	}
	return 1;
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		len=n-m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(c==3)
		{
			int sum=0;
			for(int i=1;i<=n;i++)
				sum^=a[i];
			if(sum!=b[1])
			{
				cout<<"No"<<endl;
			}
			else
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-1;i++)
					cout<<"1 ";
				cout<<endl;
			}
		}
		else if(c<=2)
		{
			bool flag=0;
			for(int i=0;i<(1<<len);i++)
			{
				if(check(i))
				{
					cout<<"Yes"<<endl;
					for(int j=0;j<len;j++)
						if((i>>j)&1)
							cout<<"2 ";
						else
							cout<<"1 ";
					cout<<endl;
					flag=1;
					break;
				}
			}
			if(!flag)
				cout<<"No"<<endl;
		}
		else if(c<=6)
		{
			int sum=0;
			for(int i=1;i<=n;i++)
				sum^=a[i];
			dp[0][1][1]=dp[1][0][0]=1;
			for(int len=2;len<=n;len++)
				for(int i=0,j=len;i<=len;i++,j--)
				{
					if(i>=2)
					{
						if(dp[i-2][j+1][1])
						{
							dp[i][j][1]=1;
							g[i][j][1]=make_pair(i-2,j+1);
						}
						if(dp[i-2][j+1][0])
						{
							dp[i][j][0]=1;
							g[i][j][0]=make_pair(i-2,j+1);
						}
					}
					if(j>=2)
					{
						if(dp[i+1][j-2][1])
						{
							dp[i][j][1]=1;
							g[i][j][1]=make_pair(i+1,j-2);
						}
						if(dp[i+1][j-2][0])
						{
							dp[i][j][0]=1;
							g[i][j][0]=make_pair(i+1,j-2);
						}
					}
				}
			bool flag=1;
			for(int i=1;i<=n;i++)
			{
				int t=sum^a[i];
				if(a[i]==b[1]&&t==b[2]&&dp[i-1][n-i][1])
				{
					cout<<"Yes"<<endl;
					tp=0;
					pair<int,int> u=make_pair(i-1,n-i);
					while(u.first+u.second>1)
					{
						pair<int,int> v=g[u.first][u.second][1];
						if(v.first+2==u.first)
							st[++tp]=1;
						else
							st[++tp]=2;
						u=v;
					}
					while(tp)
					{
						cout<<st[tp]<<" ";
						tp--;
					}
					cout<<endl;
					flag=0;
					break;
				}
				if(a[i]==b[2]&&t==b[1]&&dp[i-1][n-i][0])
				{
					cout<<"Yes"<<endl;
					tp=0;
					pair<int,int> u=make_pair(i-1,n-i);
					while(u.first+u.second>1)
					{
						pair<int,int> v=g[u.first][u.second][0];
						if(v.first+2==u.first)
							st[++tp]=1;
						else
							st[++tp]=2;
						u=v;
					}
					while(tp)
					{
						cout<<st[tp]<<" ";
						tp--;
					}
					cout<<endl;
					flag=0;
					break;
				}
			}
			if(flag)
				cout<<"No"<<endl;
			memset(dp,0,sizeof(dp));
		}
		else
		{
			bool flag=0;
			for(int i=0;i<(1<<len);i++)
			{
				if(check(i))
				{
					cout<<"Yes"<<endl;
					for(int j=0;j<len;j++)
						if((i>>j)&1)
							cout<<"2 ";
						else
							cout<<"1 ";
					cout<<endl;
					flag=1;
					break;
				}
			}
			if(!flag)
				cout<<"No"<<endl;
		}
	}
	return 0;
}
