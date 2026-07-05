#include "starmap.h"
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
constexpr int N=502;
int cid,n,m,k,p,nn,mm,kk,pp;
bool f[N][N];
void todo(){n=nn,m=mm,k=kk,p=pp;return;}
void init(int c,int t){cid=c;return;}
set<int>s[N];
void work()
{
	struct node{int x,y,z;};
	vector<node>ans;
	for(int i=1;i<=n;i=-~i)for(int j=1;j<=n;j=-~j)if(!f[i][j])s[i].insert(j);
	for(int i=1;i<=n;i=-~i)
		while((int)ans.size()<p&&s[i].size()>1)
		{
			int a=*s[i].begin(),b=*++s[i].begin();
			s[i].erase(a),s[i].erase(b),s[a].erase(i),s[b].erase(i);
			if(s[a].find(b)==s[a].end())s[a].insert(b),s[b].insert(a);
			else s[a].erase(b),s[b].erase(a);
			ans.push_back({i,a,b});
		}
	int sum=0;
	for(int i=1;i<=n;i=-~i)sum+=s[i].size();
	report(n*(n-1)/2-sum/2);
	for(auto i:ans)
	{
		vector<int>g;
		g.push_back(i.x),g.push_back(i.y),g.push_back(i.z);
		invert(g);
	}
	for(int i=1;i<=n;i=-~i)s[i].clear();
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int> v)
{
	nn=n,mm=m,kk=k,pp=p;
	todo();
	for(int i=0;i<m;i=-~i)f[u[i]][v[i]]=f[v[i]][u[i]]=1;
	for(int i=1;i<=n;i=-~i)f[i][i]=1;
	if(k==3)
	{
		work();
		for(int i=1;i<=n;i=-~i)for(int j=1;j<=n;j=-~j)f[i][j]=0;
		return;
	}
	report(n*(n-1)/2);
}
/*
哈哈。 
暴力都不会。 
为什么西西弗喜欢给传统题套交互题的外壳（虽然省选好像与西西弗没关系）。 
是为了与 IOI 接轨吗。 
期望得分 [15,15]。 
*/
