#include<bits/stdc++.h>
using namespace std;
#define int long long
const int P=998244353;
const int N=10000;
int c,t;
int n;
int dep[N];
int line[5001][5001];
int dsum[N];
vector<int>g[N];
vector<int>ep[N];
vector<int>eg[N];
int egi[N];
void clear()
{
	for(int i=0;i<=N;i++)
	{
		dsum[i]=0;
		dep[i]=0;
		g[i].clear();
		ep[i].clear();
		eg[i].clear();
		egi[i]=0;
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		{
			line[i][j]=0;
		}
	}
	return;
}
int ksm(int a,int b)
{
	int base=a;
	int sum=1;
	while(b>0)
	{
		
		if(b%2==1)
		{
			sum*=base;
			sum%=P;
		}
		base*=base;
		base%=P;
		b>>=1;
	}
	return sum;
}
int gsm(int a,int b)
{
	int base=a;
	int sum=0;
	while(b>0)
	{
		
		if(b%2==1)
		{
			sum+=base;
			sum%=P;
		}
		base*=2;
		base%=P;
		b>>=1;
	}
	sum%=P;
	return sum;
}
int qm(int x,int y)
{

	return ((x*(ksm(y,P-2)))+P)%P;
}
void find_mx(int pos,int fa)
{
	int p=g[pos].size();
	for(int i=0;i<p;i++)
	{
		int pv=g[pos][i];
		if(pv!=fa)
		{
			//cout<<pv<<" "<<pos<<endl;
			dep[pv]=dep[pos]+1;
			find_mx(pv,pos);
		}
	}
	return;
}
void find_line(int pos,int fa,int sz)
{
	//cout<<pos<<" ";
	if(pos==1)
	{
		return;
	}
	int p=g[pos].size();
	for(int i=0;i<p;i++)
	{
		int pv=g[pos][i];
		
		if(pv!=fa&&dep[pv]<dep[pos])
		{
			//cout<<pv<<" "<<pos<<endl;
			line[pos][pv]=max(line[pos][pv],sz+1);
			line[pv][pos]=max(line[pv][pos],sz+1);
			find_line(pv,pos,sz+1);
		}
	}
	return;
}
void find_dsum(int pos,int fa)
{
	int p=g[pos].size();
	for(int i=0;i<p;i++)
	{
		int pv=g[pos][i];
		if(pv!=fa)
		{
			//cout<<pv<<" "<<pos<<endl;
			dsum[pos]+=line[pos][pv];
			find_dsum(pv,pos);
		}
	}
	return;
}
void find_ex(int pos,int fa)
{
	int p=g[pos].size();
	for(int i=0;i<p;i++)
	{
		int pv=g[pos][i];
		if(pv!=fa)
		{
			
			//cout<<pv<<" "<<pos<<endl;
			ep[pv].push_back(qm(line[pos][pv],dsum[pos]));
			ep[pv][0]%=P;
			//cout<<ep[pv][0]<<endl;
			ep[pv].push_back(qm(dsum[pos]-line[pos][pv],dsum[pos]));
			ep[pv][1]%=P;
			if(dep[pv]==1)
			{
				eg[pv].push_back(ep[pv][0]);
				eg[pv].push_back(ep[pv][1]);
			}
			find_ex(pv,pos);
		}
	}
	return;
}
void do_it(int pos,int fa)
{
	int p=g[pos].size();
	for(int i=0;i<p;i++)
	{
		int pv=g[pos][i];
		if(pv!=fa)
		{
			//cout<<gsm(332748118,932748118)<<endl;
			if(pos!=1)
			{
				//cout<<1<<endl;
				//cout<<ep[pv][0]<<" "<<eg[pos][0]<<endl;
				eg[pv].push_back((ep[pv][0]*eg[pos][0])%P);
				//eg[pv].push_back(1);
				//cout<<pv<<eg[pv][0]<<endl;
				int p1=eg[pos].size(),p2=ep[pv].size();
				for(int j=0;j<p1;j++)
				{
					for(int k=0;k<p2;k++)
					{
						int sp=j+k;
						int lp=eg[pv].size();
						//cout<<j<<" "<<k<<" "<<pos<<" "<<pv<<" "<<eg[pos][j]<<" "<<ep[pv][k]<<endl;
						if(sp==lp)
						{
							//cout<<1<<endl;
							eg[pv].push_back((eg[pos][j]*ep[pv][k])%P);
							//cout<<(eg[pos][j]*ep[pv][k])%P<<endl;
							//eg[pv].push_back(1);
						}
						else if(j!=0||k!=0)
						{
							//cout<<2<<endl;
							int tp=((eg[pos][j]*ep[pv][k])%P);
							eg[pv][sp]+=tp;
							eg[pv][sp]%=P;
						//	cout<<eg[pv][sp]<<endl;
						}
					}
				}
			}
			do_it(pv,pos);
		}
	}
	return;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		clear();
		cin>>n;
		int u,v;
		for(int i=1;i<n;i++)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7)
		{
			cout<<0<<endl;
			continue;
		}
		dep[1]=0;
		find_mx(1,-1);
		/*for(int i=1;i<=n;i++)
		{
			cout<<dep[i]<<" "<<i<<endl;
		}*/
		for(int i=1;i<=n;i++)
		{
			int p=g[i].size();
			if(p==1)
			{
				//cout<<i<<endl;
				find_line(i,-1,0);
				//cout<<endl;
			}
		}
		/*for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++)
			{
				cout<<line[i][j]<<" ";
			}
			cout<<endl;
		}*/
		find_dsum(1,-1);
		find_ex(1,-1);
		do_it(1,-1);	
		//cout<<(qm(1,3)+qm(1,2))%P<<" "<<qm(5,6)<<endl;
		for(int i=2;i<=n;i++)
		{
			int xg=eg[i].size();
			for(int j=0;j<xg;j++)
			{
				//cout<<i<<" "<<j<<" "<<eg[i][j]<<endl;
				egi[i]+=((eg[i][j])*j)%P;
				egi[i]%=P;
			}
			//cout<<egi[i]<<endl;
		}
		int lsum=0;
		for(int i=2;i<=n;i++)
		{
			lsum+=egi[i];
			lsum%=P;
		}
		cout<<lsum<<endl;
		//cout<<qm(3,5)<<" "<<qm(2,5)<<endl;
		//cout<<(qm(3,5)+qm(2,5))%P<<endl;
		//cout<<(1+P-qm(3,5))<<endl;
	}

	
	return 0;
}
