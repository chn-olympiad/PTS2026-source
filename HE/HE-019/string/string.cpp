#include<bits/stdc++.h>
#define pi pair<int,int>
#define mk make_pair
#define fi first
#define se second
using namespace std;
const int N=2005,inf=1e9;
pi f[N][2];
int g[N][N][55][2];
char s[N];
int n,k;
char ans[N*2];
int main()
{
//	freopen("string2.in","r",stdin);
//	freopen("1.txt","w",stdout);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c>=1&&c<=3)
	{
		while(T--)
		{
			cin>>n>>k;
			cin>>s;
		//	cout<<"OK"<<endl;
			bool flag=0;
			for(int i=n;i<=15;i++)
			{
				for(int t=0;t<(1<<i);t++)
				{
					bool f=0;
					int ans=0;
					for(int l=0;l<i;l++)
					{
						int opt=0,p=0;
						for(int r=l;r<i;r++)
						{	
							char v=((t>>r)&1?'1':'0');
							if(p==n&&opt==0)
								f=1,opt=-1;
							else if(p<n&&opt==0)
							{
								if(s[p]==v) p++;
								else opt=(s[p]<v?-1:1);
							}
						
							if(p==n&&opt==0) f=1;
							if(opt==1||(opt==0&&p!=n)) ans++;
					//		cout<<":"<<l<<' '<<r<<' '<<f<<' '<<p<<' '<<opt<<' '<<ans<<endl;
						}
					}
					//cout<<f<<' '<<ans<<endl;
					if(ans==k&&f)
					{
						flag=1;
					//	cout<<":"<<endl;
						for(int j=0;j<i;j++)
							cout<<(t>>j&1);
						cout<<endl;
						break;
					}
				}
				if(flag)
					break;
			}
			if(!flag)
				cout<<"Impossible\n";
		}
	}
	else if(c>=4&&c<=6)
	{
		while(T--)
		{
			cin>>n>>k;
			cin>>s;
			for(int i=0;i<=k;i++) f[i][0]=f[i][1]=mk(inf,0);
			f[0][0]=mk(0,0);
			for(int i=0;i<k;i++)
			{
				for(int j=1;j<=k;j++)
				{
					int d=(j<n?j*(j+1)/2:(j+(j-n+2))*(n-1)/2);
					if(i+d>k) break;
					bool o=(j>=n);
					for(int o1=0;o1<2;o1++)
						f[i+d][o1|o]=min(f[i+d][o1|o],mk(f[i][o1].fi+j+1,(o1?j:-j)));
				}
			}
		//	cout<<"OK"<<endl;
			if(f[k][1].fi!=inf)
			{
				int pos=f[k][1].fi;
			//	cout<<pos<<endl;
				int u=k,v=1;
				while(u>0)
				{
					int z=f[u][v].se;
					v=(z>0);
					z=abs(z);
					int d=(z<n?z*(z+1)/2:(z+(z-n+2))*(n-1)/2);
				//	cout<<u<<' '<<z<<' '<<d<<endl;
					u-=d;
				//	if(z>0)
				//	{
						//ans[pos--]='1';
					//	for(int i=1;i<=z;i++) ans[pos--]='0';
					//	u-=z,v=1;
				//	}
				//	else
				//	{
					//	z=-z;
					ans[pos--]='1';
					for(int i=1;i<=z;i++) ans[pos--]='0';
					//	u-=z,v=0;
				//	}
				}
				for(int i=1;i<f[k][1].fi;i++)
					cout<<ans[i];
				cout<<endl;
			}
			else
			{
				cout<<"Impossbile\n";
			}
		}	
	}
	else if(c>=7&&c<=9)
	{
//		while(T--)
//		{
//			int m;
//			cin>>n>>m>>s;
//			for(int i=0;i<=m;i++)
//			{
//				for(int j=0;j<=m;j++)
//				{
//					for(int k=0;k<=n;k++)
//						for(int o=0;o<2;o++)
//							g[i][j][k][o]=inf;
//				}
//			}
//			cout<<"OK"<<endl;
//			g[0][0][0][0]=0;
//			for(int i=0;i<=m;i++)
//			{
//				for(int j=0;j<=m;j++)
//				{
//					for(int k=0;k<=n;k++)
//					{
//						for(int o=0;o<2;o++)
//						{
//							if(g[i][j][k][o]==inf) continue;
//							//0
//							int v1=i+j+min(k,n-1),v2=j+min(k+1,n);
//							if(v1<=m) g[v1+1][v2][0][o]=min(g[v1+1][v2][0][o],g[i][j][k][o]+1);
//							if(v1<=m) g[v1][j][min(n,k+1)][o|(k+1==n)]=min(g[v1][j][min(n,k+1)][o|(k+1==n)],g[i][j][k][o]+1);						
//							//1
//						}
//					}
//				}
//				for(int j=0;j<=m;j++)
//				{
//					for(int k=0;k<=n;k++)
//					{
//						for(int o=0;o<2;o++)
//						{
//							if(g[i][j][k][o]==inf) continue;
//							//0
//							int v1=i+j+min(k,n-1),v2=j+min(k+1,n);
//							if(v1<=m) g[v1+1][v2][0][o]=min(g[v1+1][v2][0][o],g[i][j][k][o]+1);
//							if(v1<=m) g[v1][j][min(n,k+1)][o|(k+1==n)]=min(g[v1][j][min(n,k+1)][o|(k+1==n)],g[i][j][k][o]+1);						
//							//1
//						}
//					}
//				}
//			}
//			int ans=inf;
//			for(int j=0;j<=m;j++)
//			{
//				for(int k=0;k<=n;k++)
//					ans=min(ans,g[m][j][k][1]);
//			}
//			if(ans!=inf)
//			{
//				cout<<ans<<endl;
//			}
//			else cout<<"Impossilbe\n";
//		}
	}	
	else if(c>=10&&c<=12)
	{
		
	}
}
