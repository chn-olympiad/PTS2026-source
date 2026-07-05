#include"starmap.h"
#include<iostream>
#include<vector>
using namespace std;
const int N=505;
int n,m,k,p,a[N][N],d[N];
void op(vector<int>vec)
{
	if(p--)invert(vec);
	for(int x:vec)for(int y:vec)if(x!=y)
		if(a[x][y])a[x][y]=0,--d[x],--d[y];
		else a[x][y]=1,++d[x],++d[y];
}
void init(int c,int t){}
void sol1()
{
	int r=0;
	for(int i=1;i<=n;++i)if(d[i]&1)++r;
	int res=n*(n-1)/2-r/2;
	if((res^m)&1&&!(k*(k-1)/2&1))--res;
	if(!(k*(k-1)/2&1)&&res==n*(n-1)/2-1)res-=2;
	report(res);
}
void sol2()
{
	int res=n*(n-1)/2;
	if((res^m)&1&&!(k*(k-1)/2&1))--res;
	report(res);
	// for(int i=1;i<=n;++i)if(d[i]&1)for(int j=i+1;j<=n;++j)if(d[j]&1)
	// {
	// 	vector<int>vec{i,j};
	// 	for(int p=1;p<=n;++p)if(p!=i&&p!=j&&vec.size()<k)vec.push_back(p);
	// 	op(vec);
	// }
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	::n=n,::m=m,::k=k,::p=p;
	for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)a[i][j]=i!=j;
	for(int i=0;i<m;++i)a[u[i]][v[i]]=a[v[i]][u[i]]=0;
	for(int i=1;i<=n;++i){d[i]=0;for(int j=1;j<=n;++j)d[i]+=a[i][j];}
	if(k&1)sol1();
	else sol2();
}