#include <bits/stdc++.h>
using namespace std;
const int N=205;
int CID,T,n,k;
char s[N],ans[N];
bool fl;
struct problem1{
	bool f[2010][2010][2],po[2010][2010][2];
	int px[2010][2010][2],py[2010][2010][2],e[2010][2010][2];
	int cnt(int x)
	{
		if(x>=n) return (x-(n-1))*(n-1)+(n-1)*n/2;
		return x*(x+1)/2;
	}
	void out(int x,int y,bool o)
	{
//		cout<<x<<" "<<y<<" "<<o<<endl;
		if(x==0&&y==0&&!o) return;
		out(px[x][y][o],py[x][y][o],po[x][y][o]);
		int a=px[x][y][o];
		if(e[x][y][o])
		{
			cout<<1;
			a++;
		}
		while(a<x)
		{
			cout<<0;
			a++;
		}
	}
	void solve()
	{
		if(n==1)
		{
			cout<<"Impossible\n";
			return;
		}
		if(n==2)
		{
			if(k<2) cout<<"Impossible\n";
			else
			{
				for(int i=1;i<=k;i++) cout<<0;
				cout<<"\n";
			}
			return;
		}
		if(n==3)
		{
			if(k<5) cout<<"Impossible\n";
			else if((k&1))
			{
				for(int i=1;i<=(k+1>>1);i++) cout<<0;
				cout<<"\n";
			}
			else
			{
				for(int i=1;i<=(k>>1);i++) cout<<0;
				cout<<"10\n";
			}
			return;
		}
//		cout<<cnt(2)<<endl;
//		cout<<1<<endl;
		memset(f,0,sizeof(f));
		for(int i=0;i<=k&&cnt(i)<=k;i++)
		{
			f[i][cnt(i)][i>=n]=1;
			px[i][cnt(i)][i>=n]=0;
			py[i][cnt(i)][i>=n]=0;
			po[i][cnt(i)][i>=n]=0;
			e[i][cnt(i)][i>=n]=0;
		}
		for(int i=2;i<=k;i++)
		{
			for(int j=0;j<=k;j++)
			{
				for(int l=1;l+1<=i&&cnt(l)<=j;l++)
				{
					if(l>=n)
					{
						if(f[i-l-1][j-cnt(l)][0])
						{
							f[i][j][1]=1;
							px[i][j][1]=i-l-1;
							py[i][j][1]=j-cnt(l);
							po[i][j][1]=0;
							e[i][j][1]=1;
						}
					}
					else
					{
						if(f[i-l-1][j-cnt(l)][0])
						{
							f[i][j][0]=1;
							px[i][j][0]=i-l-1;
							py[i][j][0]=j-cnt(l);
							po[i][j][0]=0;
							e[i][j][0]=1;
						}
					}
					if(f[i-l-1][j-cnt(l)][1])
					{
						f[i][j][1]=1;
						px[i][j][1]=i-l-1;
						py[i][j][1]=j-cnt(l);
						po[i][j][1]=1;
						e[i][j][1]=1;
					}
				}
			}
			if(f[i][k][1])
			{
				out(i,k,1);
				cout<<"\n";
				return;
			}
		}
		cout<<"Impossible\n";
	}
}p1;
void dfs(int x,int len)
{
	if(x>len)
	{
		bool fl1=0;
		for(int i=1;i+n-1<=len;i++)
		{
			bool fl2=1;
			for(int j=1;j<=n;j++)
			{
				if(s[j]!=ans[i+j-1])
				{
					fl2=0;
					break;
				}
			}
			if(fl2)
			{
				fl1=1;
				break;
			}
		}
		if(!fl1) return;
		int cnt=0;
		for(int i=1;i<=len;i++)
		{
			for(int j=i;j<=len;j++)
			{
				if(ans[j]!=s[j-i+1])
				{
					if(ans[j]<s[j-i+1]) cnt+=len-j+1;
					break;
				}
				if(j-i+1<n) cnt++;
			}
			if(cnt>k) break;
		}
		if(cnt==k) fl=1;
		return;
	}
	ans[x]='0';
	dfs(x+1,len);
	if(fl) return;
	ans[x]='1';
	dfs(x+1,len);
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>CID>>T;
	while(T--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++) cin>>s[i];
		s[n+1]='0'-1;
		if(CID<=3)
		{
			fl=0;
			for(int i=n;i<=15;i++)
			{
				dfs(1,i);
				if(fl)
				{
					for(int j=1;j<=i;j++) cout<<ans[j];
					cout<<"\n";
					break;
				}
			}
			if(!fl) cout<<"Impossible\n";
			continue;
		}
		if(CID<=6)
		{
			p1.solve();
			continue;
		}
	}
}
/*
4 5
4 2000
0000
4 2000
0000
4 2000
0000
4 2000
0000
4 2000
0000

*/
