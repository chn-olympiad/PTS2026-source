#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pub push_back
#define mkp make_pair
#define all(x) x.begin(),x.end()
#define Cl(x) memset(x,0,sizeof(x))
const int N=0;


void init(int c,int t){
	;
}
int query(int l,int r);



vector<int>perm(int n){
	vector<int>ans(n,-1);
	vector<int>resl(n,-1),resr(n,-1);
	auto get=[&](int l,int r){
		// cerr<<"query "<<l<<" "<<r<<"\n";
		if(l==0&&r==n-1)return n;
		if(l==0&&~resl[r])return resl[r];
		if(r==n-1&&~resr[l])return resr[l];
		int a=query(l,r);
		if(l==0)resl[r]=a;
		if(r==n-1)resr[l]=a;
		// cerr<<a<<"!!!\n";
		return a;
	};
	// int L=0,R=n-1;
	// while(L<R){
	// 	int mid=L+R>>1;
	// 	if(get(0,mid)!=0)R=mid;else L=mid+1;
	// }
	// int p0=L;
	int p0=n-1;
	while(get(0,p0))p0--;
	++p0;
	// cerr<<p0<<"\n";
	ans[p0]=0;
	for(int i=p0+1;i<n;i++)if(get(0,i)!=get(0,i-1))
		ans[i]=get(0,i-1);
	for(int i=p0-1;i>=0;i--)if(get(i,n-1)!=get(i+1,n-1))
		ans[i]=get(i+1,n-1);
	set<int>num;
	for(int i=0;i<n;i++)num.insert(i);
	for(int i=0;i<n;i++)if(~ans[i])num.erase(ans[i]);
	for(int i=n-1,lst=-1;i>p0;i--)if(~ans[i])lst=ans[i];
	else ans[i]=*num.lower_bound(lst),num.erase(ans[i]);
	for(int i=0,lst=-1;i<p0;i++)if(~ans[i])lst=ans[i];
	else ans[i]=*num.lower_bound(lst),num.erase(ans[i]);
	// for(int i=0;i<n;i++)cerr<<ans[i]<<" \n"[i==n-1];
	return ans;
}