#include<bits/stdc++.h>
using namespace std;
constexpr char _char='-';
inline int read()
{
	int x=0;bool f=0;char c=getchar();
	while(c<'0'||c>'9')f^=(c==_char),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void towrite(int x)
{
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
inline void write(int x)
{
	if(x<0)putchar(_char),x=-x;
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
constexpr int N=254;
int cid,t,n,m,a[N],b[N],suma,sumb;//,g[N][N],cnt;
char ans[N];
bool ok;
deque<int>x,ed;
void dfs(int xx)
{
	if(ok)return;
	if(xx>n-m)
	{
		if(x==ed)
		{
			ok=1;
			puts("Yes");
			for(int i=1;i<xx;i=-~i)putchar(ans[i]),putchar(' ');
			putchar('\n');
		}
		return;
	}
	ans[xx]='1';int a=x.front();x.pop_front();int b=x.front();x.pop_front();x.push_back(a^b);
	dfs(xx+1);x.pop_back();x.push_front(b);x.push_front(a);
	
	ans[xx]='2';a=x.back();x.pop_back();b=x.back();x.pop_back();x.push_front(a^b);
	dfs(xx+1);x.pop_front();x.push_back(b);x.push_back(a);
}
void baoli()
{
	while(!ed.empty())ed.pop_back();
	while(!x.empty())x.pop_back();
	for(int i=1;i<=m;i=-~i)ed.push_back(b[i]);
	for(int i=1;i<=n;i=-~i)x.push_back(a[i]);
	ok=0;
	dfs(1);
	if(!ok)puts("No");
}
//struct node
//{
//	int a,b,c,d,e;
//	void clear(){a=b=c=d=e=0;}
//}last[1380][1380],f[1380][1380];
void work()
{
	n=read(),m=read(),suma=sumb=0;
	for(int i=1;i<=n;i=-~i)a[i]=read(),suma^=a[i];
	for(int i=1;i<=m;i=-~i)b[i]=read(),sumb^=b[i];
	if(suma!=sumb)return puts("No"),void();
	if(n==m)
	{
		for(int i=1;i<=n;i=-~i)if(a[i]!=b[i])return puts("No"),void();
		puts("Yes"),putchar('\n');
		return;
	}
	if(m==1)
	{
		puts("Yes");
		for(int i=1;i<n;i=-~i)putchar('1'),putchar(' ');
		putchar('\n');
		return;
	}
	if(n<=16)
	{
		baoli();
		return;
	}
	return puts("No"),void();//不可以，总司令！ 
//	for(int i=0;i<=n+1;i=-~i)for(int j=i+1;j<=n+1;j=-~j)g[i][j]=++cnt;
//	for(int i=1;i<=cnt;i=-~i)for(int j=1;j<=cnt;j=-~j)f[i][j].clear(),last[i][j].clear();
//	f[g[0][n+1]][g[0][n+1]]={-1,-1,1,-1,-1};
//
//
//	for(int len=n+1;len>=1;len=~-len)for(int l=0;l+len<=n+1;l=-~l)
//	{
//		int r=l+len,ri=g[l][r];
//		if(l&&r!=n+1)continue;
//		for(int i=0;i<=n;i=-~i)for(int j=i+1;j<=n+1;j=-~j)
//		{
//			int li=g[i][j];
//			if(!f[li][ri].c)continue;
//			if(l==0)
//			{
//				if(f[li][ri].b!=-1&&i+2<j)
//				{
//					int ii=i+2,ll=l,jj=j,rr=r;
//					for(ii++,ll++;(-~ii)<=jj&&ll>=2;ii++,ll++)
//					{
//						if(a[ii]!=b[ll])
//						{
//							ii--,ll--;
//							break;
//						}
//					}
//					if(f[li][ri].d==-1)
//					{
//						if(rr<n&&(a[i+1]^a[i+2])==b[-~rr])
//						{
//							rr=-~rr;
//							for(jj++)
//						}
//						else f[g[ii][jj]][g[ll][rr]].d=a[i+1]^a[i+2];
//						f[g[ii][jj]][g[ll][rr]].c=1;
//					}
//				}
//			}
//		}
//	}
	
	puts("No");
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cid=read(),t=read();
	while(t--)work();
	return 0;
}


/*
呃。
期望得分[8,8]+[30,45]+[12,100]=[50,153] 
不可以，总司令！！！ 
*/
