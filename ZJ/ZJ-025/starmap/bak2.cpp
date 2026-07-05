#include"starmap.h"
#include<iostream>
#include<vector>
using namespace std;
const int N=505;
int n,m,k,p,pp[N],a[N][N],d[N];
void op(vector<int>vec)
{
	if(p>1)invert(vec),--p;
	for(int x:vec)for(int y:vec)if(x!=y)
		if(a[x][y])a[x][y]=0,--d[x];
		else a[x][y]=1,++d[x];
}
void op(int x,int y,int z,int w)
{
	vector<int>vec;
	for(int i=1;i<=n;++i)if(i!=x&&i!=y&&i!=z&&i!=w&&vec.size()<k-2)vec.push_back(i);
	vector<int>v1=vec,v2=vec,v3=vec,v4=vec;
	v1.push_back(x),v1.push_back(y);
	v2.push_back(y),v2.push_back(z);
	v3.push_back(z),v3.push_back(w);
	v4.push_back(w),v4.push_back(x);
	if(p>1)invert(v1),--p;
	if(p>1)invert(v2),--p;
	if(p>1)invert(v3),--p;
	if(p>1)invert(v4),--p;
	a[x][y]^=1,a[y][x]^=1;
	a[y][z]^=1,a[z][y]^=1;
	a[z][w]^=1,a[w][z]^=1;
	a[w][x]^=1,a[x][w]^=1;
}
void op3(int x,int y,int z)
{
	if(p>1)invert(vector<int>{x,y,z}),--p;
	a[x][y]^=1,a[y][x]^=1;
	a[y][z]^=1,a[z][y]^=1;
	a[z][x]^=1,a[x][z]^=1;
}
void init(int c,int t){}
void sol1()
{
	int r=0;
	for(int i=1;i<=n;++i)if(d[i]&1)++r;
	int res=n*(n-1)/2-r/2,f1=0,f2=0;
	if(!(k*(k-1)/2&1)&&!r&&(res^m)&1)res-=3;
	else 
		if(k*(k-1)/2&1){if((res^m)&1)f1=1;}
		else if((res^m)&1)--res,f2=1;
	report(res);
	if(f1&&k!=3)
	{
		vector<int>vec;
		for(int i=1;i<=k;++i)vec.push_back(i);
		op(vec);
	}
	if(f2)
	{
		for(int i=1;i<=n;++i)if(d[i]&1){swap(pp[1],pp[i]);break;}
		for(int i=pp[1]+1;i<=n;++i)if(d[i]&1){swap(pp[2],pp[i]);break;}
	}
	for(int i=f2?3:1,j;i<=n;++i)if(d[pp[i]]&1)
	{
		j=i+1;
		while(~d[pp[j]]&1)++j;
		a[pp[i]][pp[j]]^=1,a[pp[j]][pp[i]]^=1;
		i=j;
	}
}
void sol2()
{
	int res=n*(n-1)/2,f1=0,f2=0;
	if(k*(k-1)/2&1){if((res^m)&1)f1=1;}
	else if((res^m)&1)f2=1,--res;
	report(res);
	if(f1)
	{
		vector<int>vec;
		for(int i=1;i<=k;++i)vec.push_back(i);
		op(vec);
	}
	for(int i=1,j;i<=n;++i)if(d[i]&1)
	{
		j=i+1;
		while(~d[j]&1)++j;
		vector<int>vec;
		for(int p=1;p<=n;++p)if(p!=i&&p!=j&&vec.size()<k-1)vec.push_back(p);
		vector<int>v1=vec,v2=vec;
		v1.push_back(i),v2.push_back(j);
		op(v1),op(v2);
		i=j;
	}
	if(f2)
	{
		vector<int>vec;
		for(int i=3;i<=k+1;++i)vec.push_back(i);
		vector<int>v1=vec,v2=vec;
		v1.push_back(1),v2.push_back(2);
		op(v1),op(v2);
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	::n=n,::m=m,::k=k,::p=p;
	for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)a[i][j]=i!=j;
	for(int i=0;i<m;++i)a[u[i]][v[i]]=a[v[i]][u[i]]=0;
	for(int i=1;i<=n;++i)d[i]=0,pp[i]=i;
	for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)d[i]+=a[i][j];
	if(k&1)sol1();
	else sol2();
	for(int i=n;i>=4;--i)for(int p=1,q;p<i;++p)if(a[pp[i]][pp[p]])
	{
		q=p+1;
		while(!a[pp[i]][pp[q]])++q;
		if(k==3){op3(pp[i],pp[p],pp[q]);p=q;continue;}
		int x=1;
		while(pp[x]==pp[p]||pp[x]==pp[i]||pp[x]==pp[q])++x;
		op(pp[p],pp[i],pp[q],pp[x]);
		p=q;
	}
	if(k==3&&a[1][2])op3(1,2,3);
}