#include<bits/stdc++.h>
#include<bitset>
using namespace std;
const int N=210,K=3010;
bool Mst;
int tid,t;
int n,k;
int a[K*2],la;
int nxt[N];
char s[N];
int zhuan[N][2][3]; 
bitset<K*2> f[K+N][N][2];

bool Med;
signed main()
{
//	cerr<<(&Mst-&Med)/1048576.0<<"\n";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>tid>>t;
	while(t--)
	{
		cin>>n>>k;
		scanf("%s",s+1);
		s[n+1]='2';
		nxt[0]=-1;
		for(int i=1;i<=n;i++)
		{
			int p=nxt[i-1];
			while(p>=0 && s[p+1]!=s[i]) p=nxt[p];
			nxt[i]=p+1;
//			cerr<<nxt[i]<<" ";
		}
//		cerr<<"\n";
		
		for(int i=0;i<=n;i++)
		{
			for(int j=0;j<2;j++)
			{
				int p=i,sm=0,s1=0;
				while(p>=0 && s[p+1]!=j+'0')
				{
					sm=sm+min(p,n-1);
					if(p<n && j+'0'<s[p+1]) s1++;
					p=nxt[p];
				}
				int p1=p;
				while(p1>=0)
				{
					if(s[p1+1]!=j+'0')
					{
//						cerr<<p1<<"\n";
						sm=sm+min(p1,n-1);
						if(p1<n && j+'0'<s[p1+1]) s1++;
					}
					p1=nxt[p1];
				}
				p++;
				zhuan[i][j][0]=p;
				zhuan[i][j][1]=sm;
				zhuan[i][j][2]=s1;
//				cerr<<i<<" "<<j<<" "<<p<<" "<<sm<<" "<<s1<<"\n";
			}
		}
		//×ªÒÆÊý×é
		for(int i=0;i<=k+n;i++)
		{
			for(int j=0;j<=n;j++)
			{
				for(int s=0;s<2;s++)
				{
					f[i][j][s]=0;
				}
			}
		}
		for(int i=0;i<=n;i++)
		{
			int p=i,sm=0;
			while(p>=0)
			{
				sm=sm+min(p,n-1);
				p=nxt[p];
			}
			f[0][i][1][sm]=1;
		}
		bitset<K*2> F,G;
		for(int i=0;i<=k;i++)
		{
			F[i]=1;
		}
//		if(k<=500)
		{
			int len=-1;
			for(int i=1;i<=k+n;i++)
			{
				for(int j=0;j<=n;j++)
				{
					for(int ss=0;ss<2;ss++)
					{
						for(int t=0;t<2;t++)
						{
							int j1=zhuan[j][t][0],sm=zhuan[j][t][1]+i*zhuan[j][t][2];
							G=f[i-1][j1][ss|(j1==n)]<<sm;
							G&=F;
							f[i][j][ss]|=G;
//							for(int l=sm;l<=k;l++)
//							{
//								f[i][j][ss][l]=f[i][j][ss][l]|f[i-1][j1][ss|(j1==n)][l-sm];
//							}
						}
					}
				}
				if(f[i][0][0][k])
				{
//					cerr<<i<<"\n";
					len=i;
					break;
				}
			}
//			cerr<<len<<"\n";
			if(len<0)
			{
				cout<<"Impossible\n";
				continue;
			}
			int i=len,j=0,ss=0,res=k;
			la=0;
			while(i)
			{
				for(int t=0;t<2;t++)
				{
					int j1=zhuan[j][t][0],sm=zhuan[j][t][1]+i*zhuan[j][t][2];
					if(res>=sm && f[i-1][j1][ss|(j1==n)][res-sm])
					{
						a[++la]=t;
						j=j1,ss|=(j1==n),res-=sm;
						break;
					}
				}
				i--;
			}
			for(int i=1;i<=la;i++)
			{
				cout<<a[i];
			}
			cout<<endl;
		}
		//DP O(nk^3)
	}
}
/* 
*/
