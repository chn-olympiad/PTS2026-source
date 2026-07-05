#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[50100],dis[50100],ans[50100],findnew;
//////////////(((((((((
/*
int f[50100],m,ooo;
int query(int l,int r)
{
	m++;
	for(int i=0;i<=ooo;i++) f[i]=0;
	for(int i=l;i<=r;i++) f[ans[i]]=1;
	for(int i=0;i<=ooo;i++)
		if(f[i]==0)
		{
			//cout<<l<<' '<<r<<" m="<<m<<" i="<<i<<endl;
			return i;
		}	
}
*/
/////////////))))))))))
void init(int c, int t)
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	return;
}
int findnumber(int el,int er,int e,int lr,int n)//l=0,r=1;
{
	int l,r,mid,kkk;
	if(lr==1)//r
	{
		l=er+1;
		r=n-1;
		while(l<r)
		{
			//cout<<l<<' '<<r<<"((((("<<endl;
			mid=(l+r)/2;
			kkk=query(el,mid);
			if(kkk==e) l=mid+1;
			else r=mid;
			//cout<<l<<' '<<r<<")))))"<<endl;
		}
		kkk=query(el,r);
		if(kkk>e)
		{        
			findnew=kkk;
			return r;
		}
		else return -1;
	}
	else//l
	{
		l=0;
		r=el-1;
		while(l<r)
		{
			if(r-l==1) break;
			//cout<<l<<' '<<r<<"((((("<<endl;
			mid=(l+r)/2;
			kkk=query(mid,er);
			if(kkk==e) r=mid;
			else l=mid;
			//cout<<l<<' '<<r<<")))))"<<endl;
		}
		int yl,yr;
		yl=query(l,er);
		yr=query(r,er);
		kkk=-1;
		//cout<<"ylr"<<yl<<' '<<yr<<endl;
		if(yl>e)
		{
			findnew=yl;
			kkk=l;
		}
		if(yr>e)
		{
			findnew=yr;
			kkk=r;
		}
		return kkk;
	}
	return -1;
}
std::vector<int> perm(int n)
{
	for(int i=0;i<=n;i++)
	{
		a[i]=0;
		dis[i]=0;
	}
	//find0
	int o,u=n-1,nl,nr,cnt,herenumber,yyy;
	findnew=query(0,0);
	if(findnew==1) o=0;
	else o=findnumber(0,0,0,1,n);
	nl=o,nr=o,herenumber=1;
	a[o]=0;
	dis[o]=1;
	//cout<<"o="<<o<<endl;cout<<"kkkkkkk"<<endl;
	while(u)
	{
		cnt=findnumber(nl,nr,herenumber,1,n);
		if(cnt==-1) cnt=findnumber(nl,nr,herenumber,0,n);
		a[cnt]=herenumber;
		dis[cnt]=1;
		u--;
		//cout<<"herenumber"<<herenumber<<"cnt"<<cnt<<"new"<<findnew<<endl;
		if(cnt<nl) nl=cnt;
		if(nr<cnt) nr=cnt;
		if(findnew>herenumber+1)
		{
			for(int i=herenumber+1;i<=findnew-1;i++)
			{
				yyy=0;
				for(int j=nl;j<=nr;j++)
					if(dis[j]==0&&yyy==0)
					{
						dis[j]=1;
						a[j]=i;
						u--;
						yyy=1;
					}
			}
		}
		herenumber=findnew;
		
	}
	//for(int i=0;i<n;i++) cout<<a[i]<<' ';cout<<endl;
	vector<int> w;
	for(int i=0;i<n;i++) w.push_back(a[i]);
	return w;
}
/*
10
8 1 7 0 2 3 5 6 4 9
7 1 8 0 2 3 5 6 4 9
6
4 2 3 5 0 1
int b[1010];
int finda(int l,int r)
{
	for(int i=0;i<=ooo;i++) f[i]=0;
	for(int i=l;i<=r;i++) f[a[i]]=1;
	for(int i=0;i<=ooo;i++)
		if(f[i]==0)
			return i;
}
int findb(int l,int r)
{
	for(int i=0;i<=ooo;i++) f[i]=0;
	for(int i=l;i<=r;i++) f[b[i]]=1;
	for(int i=0;i<=ooo;i++)
		if(f[i]==0)
			return i;
}
int main()
{
	cin>>ooo;
	for(int i=0;i<ooo;i++) cin>>a[i];
	for(int i=0;i<ooo;i++) cin>>b[i];
	int e=1;
	for(int i=0;i<ooo;i++)
		for(int j=i;j<ooo;j++)
			if(finda(i,j)!=findb(i,j))
			{
				cout<<i<<' '<<j<<' '<<finda(i,j)<<' '<<findb(i,j)<<endl;
				e=0;
			}
	cout<<e;
	return 0;
}
int main()//////////////
{
	cin>>ooo;
	for(int i=0;i<ooo;i++) cin>>ans[i];
	vector<int> eee;
	eee=perm(ooo);
	for(int i=0;i<ooo;i++) cout<<eee[i];
	return 0;
}*/
