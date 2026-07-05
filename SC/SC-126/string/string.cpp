#include <iostream>
#include <cstdio>
using namespace std;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
const int inf=1e9;
int C,T,n,k,m,ans[20],f[2005][2],g[2005][2],t[2005][2];
bool b[205][2005][2][2];
struct node
{
	int x,y,z,o;
}fr[205][2005][2][2];
string a;
bool check()
{
	bool o=false;
	for(int i=1;i<=m-n+1&&!o;i++)
	{
		bool flag=true;
		for(int j=i;j<=i+n-1&&flag;j++)
			if(ans[j]!=a[j-i+1]-'0') flag=false;
		if(flag) o=true;
	}
	if(!o) return false;
	int cnt=0;
	for(int i=1;i<=m;i++)
	{
		bool flag=false;
		for(int j=i;j<=m;j++)
		{
			if(j-i+1<=n&&ans[j]&&a[j-i+1]=='0'&&!flag) break;
			if(j-i+1<=n&&!ans[j]&&a[j-i+1]=='1'&&!flag) flag=true;
			if(j-i+1<n) cnt++;
			else cnt+=flag;
		}
	}
//	for(int i=1;i<=m;i++) cout<<ans[i];
//	cout<<':'<<cnt<<endl;
	return cnt==k;
}
void solve1()
{
	bool flag=false;
	for(int i=n;i<=15;i++)
	{
		m=i;
		for(int j=0;j<1<<i;j++)
		{
			for(int k=1;k<=i;k++)
			{
				if((j&(1<<(k-1)))) ans[k]=1;
				else ans[k]=0;
			} 
			if(check())
			{
				flag=true;
				break;
			}
		}
		if(flag)
		{
			for(int j=1;j<=m;j++) putchar(ans[j]+'0');
			putchar('\n');
			break;
		}
	}
	if(!flag) puts("Impossible");
}
void dfs(int u,int o)
{
	if(!u) return;
	int x=t[u][o],y=g[u][o];
	if(y<0) dfs(-y,0);
	else dfs(y,o);
	if(y) putchar('1');
	while(x--) putchar('0');
}
void solve2()
{
	f[0][1]=inf;
	for(int i=1;i<=k;i++)
	{
		f[i][0]=f[i][1]=inf;
		for(int j=1;j<n;j++)
		{
			int v=j*(j+1)/2;
			if(v>i) break;
			int o=1;
			if(i==v) o=0;
			if(f[i-v][0]+o+j<f[i][0])
			{
				f[i][0]=f[i-v][0]+o+j;
				g[i][0]=i-v;
				t[i][0]=j;
			}
			if(f[i-v][1]+o+j<f[i][1])
			{
				f[i][1]=f[i-v][1]+o+j;
				g[i][1]=i-v;
				t[i][1]=j;
			}
		}
		for(int j=n;;j++)
		{
			int v=n*(n-1)/2+(j-n+1)*(n-1);
			if(v>i) break;
			int o=1;
			if(i==v) o=0;
			if(f[i-v][0]+o+j<f[i][1])
			{
				f[i][1]=f[i-v][0]+o+j;
				g[i][1]=v-i;
				t[i][1]=j;
			}
			if(f[i-v][1]+o+j<f[i][1])
			{
				f[i][1]=f[i-v][1]+o+j;
				g[i][1]=i-v;
				t[i][1]=j;
			}
		}
	}
	if(f[k][1]==inf) puts("Impossible");
	else
	{
//		cout<<f[k][1];
		dfs(k,1);
		putchar('\n');
	}
}
void dfs2(node p)
{
	if(!p.x) return;
	node q=fr[p.x][p.y][p.z][p.o];
	int len=p.x-q.x;
	while(len--) putchar(p.z+'0');
	dfs2(q);
}
void solve3()
{
	b[0][0][0][0]=b[0][0][1][0]=true;
	for(int i=1;i<=200;i++)
	{
		for(int j=0;j<=k;j++)
		{
			b[i][j][0][0]=b[i][j][1][0]=b[i][j][0][1]=b[i][j][1][1]=false;
			for(int o=1;o<=i;o++)
			{
				//0
				int v=(i-o+1+i)*o/2;
				if(j>=v)
				{
					if(b[i-o][j-v][1][0])
					{
						b[i][j][0][0]=true;
						fr[i][j][0][0]={i-o,j-v,1,0};
					}
					if(b[i-o][j-v][1][1])
					{
						b[i][j][0][1]=true;
						fr[i][j][0][1]={i-o,j-v,1,1};
					}
				}
				//1
				if(o<n) v=(i-o+1+i)*o/2;
				else v=(i-o+1+i-o+n-1)*(n-1)/2+(o-n+1)*(n-1);
				if(j>=v)
				{
					if(o<n)
					{
						if(b[i-o][j-v][0][0])
						{
							b[i][j][1][0]=true;
							fr[i][j][1][0]={i-o,j-v,0,0};
						}
						if(b[i-o][j-v][0][1])
						{
							b[i][j][1][1]=true;
							fr[i][j][1][1]={i-o,j-v,0,1};
						}
					}
					else
					{
						if(b[i-o][j-v][0][0])
						{
							b[i][j][1][1]=true;
							fr[i][j][1][1]={i-o,j-v,0,0};
						}
						if(b[i-o][j-v][0][1])
						{
							b[i][j][1][1]=true;
							fr[i][j][1][1]={i-o,j-v,0,1};
						}
					}
				}
//				if(b[i][j][0]&&b[i][j][1]) break;
			}	
		}
		if(b[i][k][0][1])
		{
			dfs2({i,k,0,1});
			putchar('\n');
			return;
		}
		if(b[i][k][1][1])
		{
			dfs2({i,k,1,1});
			putchar('\n');
			return;
		}
	}
	puts("Impossible");
}
int main()
{
//	freopen("string3.in","r",stdin);
//	freopen("cdo.out","w",stdout);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=read();
	T=read();
	while(T--)
	{
		n=read();
		k=read();
		cin>>a;
		a=' '+a;
		if(C<=3)
		{
			solve1();
			continue;
		}
		if(C<=6)
		{
			solve2();
			continue;
		}
		if(C<=9)
		{
			solve3();
			continue;
		}
		puts("Impossible");
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 1
3 9
101

0 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111

0 5
48 1592
111111111111111111111111111111111111111111111111
*/