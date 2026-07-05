//搞笑吧，什么T2，被两天T2创死了，退役快乐 /ll
//永远不会做adhoc 
/*
CSP 400
NOIP 293
省选考的比NOIP还低
我在训什么啊。
至少有9勾了 
AFO 
*/
#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define mp make_pair
#define vii vector<int>
#define pb push_back
#define ppb pop_back
#define vpi vector<pii>
#define fi first
#define sec second
#define qii queue<int>
using namespace std;
const int N=3e4+5,inf=1e9;
void init(int c,int t){return ;}
int query(int l,int r);
map<pii,int>T;
int liml[N],limr[N];
set<int>S;
int a[N];
int Query(int l,int r)
{
	if(T.find(mp(l,r))!=T.end())return T[mp(l,r)];
	else T[mp(l,r)]=query(l,r);
	return T[mp(l,r)];
}
void make(int x,int y)
{
	int p=*S.lower_bound(x);
	liml[y]=inf,S.erase(p),a[p]=y;
}
std::vector<int> perm(int n)
{
	S.erase(S.begin(),S.end()),T.clear();
	for(int i=0;i<n;i++)S.insert(i);
	for(int i=0;i<n;i++)a[i]=-1,liml[i]=0,limr[i]=n-1;
	int l=0,r=n-1,L=n,R=n;
	while(max(L,R)>1)
	{
		if(L>=R)
		{
			if(L==n)l++;
			else l+=2;
			int lasl=l;
			while(Query(l,r)==L)l++;
			l--,make(l,Query(l+1,r));
			for(int i=a[l]+1;i<L;i++)liml[i]=max(liml[i],l),limr[i]=min(limr[i],r);
			L=a[l];
		}
		else
		{
			if(R==n)r--;
			else r-=2;
			while(Query(l,r)==R)r--;
			r++,make(r,Query(l,r-1));
			for(int i=a[r]+1;i<R;i++)liml[i]=max(liml[i],l),limr[i]=min(limr[i],r);
			R=a[r];
		}
	}
	for(int i=0;i<n;i++)if(liml[i]!=inf)make(liml[i],i);
	vector<int>A;
	for(int i=0;i<n;i++)A.pb(a[i]);
	return A;
}
