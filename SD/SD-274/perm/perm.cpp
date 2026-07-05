#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=50005;
int A[N],B[N],C[N],tot;
int pre[N],nex[N];
vector<int>R;
map<int,int>mp[N];
struct node
{
	int i,x;
	bool operator<(const node&b)const
	{
		return x>b.x;
	}
}H[N];
void init(int c,int t)
{
	return ;
}
int mquery(int l,int r)
{
	if(mp[l].count(r)) return mp[l][r];
	int c=query(l,r);
	return mp[l][r]=c;
}
std::vector<int>perm(int n)
{
	//一个环求最小值(必须经过一个点)
	//发现我们只能做到求前后缀最小值
	//暴力就可以65分 
	//然后呢？
	//求出0后范围瞬间小了一半！！
	//全程只能求0-?或?-n-1的答案！！！ 
	//天不亡我！！！！！！ 
	R.clear(),tot=0;
	for(int i=0;i<n;i++)
		A[i]=-1,B[i]=0,mp[i].clear(),H[i].i=i,H[i].x=0,pre[i]=nex[i]=0;
	mp[0][n-1]=n;
	int kk=0;
	for(int i=0;i<n;i++)
	{
		int c=mquery(i,n-1);
		if(c==0)
		{
			kk=i-1;
			break;
		}
		if(i!=0) pre[i-1]=c;
	}
	for(int i=n-1;i>=kk;i--)
	{
		int c=mquery(0,i);
		if(i!=n-1) nex[i+1]=c; 
	}
	A[0]=pre[0];
	A[n-1]=nex[n-1];
	pre[kk]=nex[kk]=0;
	for(int i=0;i<n;i++)
		H[i].x=max(pre[i],nex[i]);
	for(int i=1;i<n;i++)
		if(pre[i]!=pre[i-1])
			A[i]=pre[i];
	for(int i=n-2;i>=0;i--)
		if(nex[i]!=nex[i+1])
			A[i]=nex[i];
	sort(H,H+n);
	for(int i=0;i<n;i++)
		if(A[i]!=-1) B[A[i]]=1;
	for(int i=0;i<n;i++)
		if(B[i]==0) C[++tot]=i;
	for(int i=0;i<n;i++)
		if(A[H[i].i]==-1) A[H[i].i]=C[tot],tot--;
	for(int i=0;i<n;i++)
		R.push_back(A[i]);
	return R;
}
