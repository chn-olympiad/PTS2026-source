//GZ-001 遵义市第四中学 安睿峰 
#include<bits/stdc++.h>
using namespace std;
int c,t,n,l[5010],sum[5010],vi[5010];
struct node{int x,y;}a[5010],s,r[5010];
vector<int>v[5010];
void js(node &x,node &y)
{
	x.x=x.x*y.y+x.y*y.x;
	x.y*=y.y;
	int ss=__gcd(x.x,x.y);
	x.x/=ss;x.y/=ss;
}
int in()
{
	int s=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')
	{
		if(c=='-')  f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')  s=s*10+c-'0',c=getchar();
	return s*f;
}
void dfs1(int fa,int ch)
{
	for(int i=0;i<v[ch].size();i++)
	{
		int x=v[ch][i];
		if(x!=fa)  dfs1(ch,x),l[ch]=max(l[ch],l[x]+1);
	}
}
void dfs2(int fa,int ch)
{
	if(v[ch].size()==1)  return ;
	for(int i=0;i<v[ch].size();i++)
	{
		int x=v[ch][i];
		if(x!=fa)  dfs2(ch,x),sum[ch]+=l[x];
	}
	for(int i=0;i<v[ch].size();i++)
	{
		int x=v[ch][i];
		if(x!=fa)  a[x].x=l[x]/__gcd(l[x],sum[ch]),a[x].y=sum[ch]/__gcd(l[x],sum[ch]);
	}
}
void dfs4(int g,int w,int num,int nx,int ny)
{
	if(g==num)
	{
		int ss=__gcd(nx,ny);
		nx/=ss;ny/=ss;
		node no={nx,ny};
		js(s,no);
		return ;
	}
	for(int i=w;i<=num;i++)
	{
		if(!vi[i])
		{
			vi[i]=1;
			dfs4(g+1,w+1,num,nx*r[i].x/__gcd(nx*r[i].x,ny*r[i].y),ny*r[i].y/__gcd(nx*r[i].x,ny*r[i].y));
			vi[i]=0;
		}
		dfs4(g,w+1,num,nx,ny);
	}
}
node get(int num)
{
	node x;x.x=0,x.y=1;
	for(int i=1;i<=num;i++)  dfs4(i,1,num,1,1);
}
void dfs3(int fa,int ch,int num)
{
	if(v[ch].size()==1)  return ;
	num++;
	for(int i=0;i<v[ch].size();i++)
	{
		int x=v[ch][i];
		if(x!=fa)  r[num].x=a[x].x,r[num].y=a[x].y,get(num),dfs3(ch,x,num);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=in();t=in();
	while(t--)
	{
		s.x=0;s.y=1;
		n=in();
		for(int i=1;i<n;i++)
		{
			int x,y;
			x=in();y=in();
			v[x].push_back(y);v[y].push_back(x);
		}
		dfs1(0,1);for(int i=1;i<=n;i++)  l[i]++;
		dfs2(0,1);
		dfs3(0,1,0);
		cout<<s.x<<endl;
		for(int i=1;i<=n;i++)
		{
			v[i].clear();
			l[i]=0;
			sum[i]=0;
		}
	}
	return 0;
}
