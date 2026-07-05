#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const ull B=998244353;
unordered_map<ull,int>mp;
bitset<114514>bx;
int N,P,ID,mx,tot,top,F[114514],f[505][505],op[114514],Aop[114514];
void init(int c,int t){
	ID=c;
	return;
}
//report:·µ»Ø´ð°¸
//invert:²Ù×÷ 
void mk(int x)
{
	vector<int>pre;
	for(int i=1;i<=N;i++)
		if(x&(1<<(i-1)))
		{
			for(auto it:pre)
				f[it][i]^=1;
			pre.push_back(i);
		}
}
void dg(int x)
{
	int cnt=0;ull X=1;
	for(int i=1;i<=N;i++)
		for(int j=1;j<=N;j++)
			cnt+=f[i][j],X=X*2+f[i][j];
	if(mp[X])
		return;
	mp[X]=1;
	if(cnt>mx)
	{
		mx=cnt,tot=x-1;
		for(int i=1;i<x;i++)
			Aop[i]=op[i];
	}
	if(x>=P)
		return;
	for(int i=1;i<=top;i++)
		if(!bx[i])
		{
			op[x]=F[i];
			bx[i]=1,mk(F[i]);
			dg(x+1);
			bx[i]=0,mk(F[i]);
		}
}
int popcount(int x)
{
	int cnt=0;
	while(x)
		x-=x&-x,cnt++;
	return cnt;
}
struct node{
	int x,y,z;
};
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	N=n,P=p;
	for(int i=1;i<=N;i++)
		for(int j=1;j<=N;j++)
			f[i][j]=0;
	for(int i=0;i<m;i++)
		f[u[i]][v[i]]=1;
	if(ID<=2)
	{
		mp.clear();
		ll W=1;
		for(int i=N;N-i+1<=k;i--)
			W*=i;
		for(int i=k;i>=1;i--)
			W/=i;
//		cout<<"Out0\n";
		p=min(1ll*p,W);
		mx=-1,bx=0,top=0;
		for(int i=0;i<(1<<N);i++)
			if(popcount(i)==k)
				F[++top]=i;
//		cout<<p<<" P\n";
		dg(1);
		report(mx);
//		cout<<mx<<" Mx\n";
		for(int i=1;i<=tot;i++)
		{
			vector<int>Op;
			for(int j=1;j<=N;j++)
				if(Aop[i]&(1<<(j-1)))
					Op.push_back(j);
//			cout<<Aop[i]<<":";
//			for(auto it:Op)
//				cout<<it<<" ";
//			cout<<"Op\n";
			invert(Op);
		}
//		cout<<"Out\n";
		return;
	}
	else if(ID>=5&&ID<=7)
	{
		int cnt=m;
		vector<node>op;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					if(!f[i][j]&&!f[j][k]&&!f[i][k]&&p)
					{
						cnt+=3,p--;
						f[i][j]=1,f[j][k]=1,f[i][k]=1;
						op.push_back({i,j,k});
					}
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					if(f[i][j]+f[j][k]+f[i][k]==1&&p)
					{
						cnt++,p--;
						f[i][j]^=1,f[j][k]^=1,f[i][k]^=1;
						op.push_back({i,j,k});
					}
//		if(p>0)
//		{
//			if(m%2!=(n*(n-1)/2)%2)
//				cnt=(n*(n-1)/2)-1;
//			else
//				cnt=(n*(n-1)/2);
//		}
//		cout<<p<<"\n";
		report(cnt);
		for(auto it:op)
		{
			vector<int>S={it.x,it.y,it.z};
			invert(S);
		}
		return;
	}
	report(m);
	return;
}
/*
grader.cpp -o starmap -std=gnu++14 -O2 -static
*/
