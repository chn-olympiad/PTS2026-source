#include<bits/stdc++.h>
#include"perm.h"
#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define mkp make_pair
#define all(x) x.begin(),x.end()
#define SZ(x) ((int)x.size())
#define F(i,a,b) for(int i=(a),i##end=(b);i<=i##end;++i)
#define dF(i,a,b) for(int i=(a),i##end=(b);i>=i##end;--i)
#define inf 1000000000
#define infll 1000000000000000000ll
using namespace std;
template<typename T>inline void chkmax(T&x,const T&y){ x=max(x,y); }
template<typename T>inline void chkmin(T&x,const T&y){ x=min(x,y); }
int testid;
const int maxn=30005;
void init(int c, int t){
	testid=c;
}
// mex=min(U-[l,r])
int a[maxn],b[maxn],down[maxn];
vector<int>vec[maxn];
std::vector<int> perm(int n){
	int pos=n-1;
	F(i,0,n-1)a[i]=b[i]=0;
	F(i,0,n-2){
		a[i]=query(i+1,n-1);
		if(!a[i]){
			pos=i,b[pos]=0;
			break;
		}
	}
	F(i,pos+1,n-1)b[i]=query(0,i-1);
	vector<int>ans(n,-1);
	vector<bool>vis(n,0),tag(n,0);
	int mn=inf;
	F(i,0,pos)if(a[i]<mn)ans[i]=mn=a[i],tag[i]=1;
	mn=inf;
	dF(i,n-1,pos)if(b[i]<mn)ans[i]=mn=b[i],tag[i]=1;
	F(i,0,n-1)if(ans[i]!=-1)vis[ans[i]]=1;
	int lst=0;
	F(i,1,pos)if(tag[i]){
		F(j,lst+1,i-1)down[j]=a[j]+1;
		lst=i;
	}
	lst=n-1;
	dF(i,n-2,pos)if(tag[i]){
		F(j,i+1,lst-1)down[j]=b[j]+1;
		lst=i;
	}
	vector<int>stk;
	F(i,0,n)vec[i].clear();
	F(i,0,n-1)if(ans[i]==-1)vec[down[i]].push_back(i);
	int hav=-1;
	F(x,0,n-1)if(!vis[x]){
		while(hav<x){
			++hav;
			for(int&j:vec[hav])stk.push_back(j);
		}
		ans[stk.back()]=x;
		stk.pop_back();
	}
	return ans;
}
// g++ grader.cpp A.cpp -o a -std=gnu++14 -O2 -static