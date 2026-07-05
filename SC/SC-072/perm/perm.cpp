#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
using namespace std;
namespace baoli{
	const int N=3e4+5;
	bool vis[N];
	set<int> s;
	pii pos[N];
	vector<int> solve(int n){
		vector<int> ans;
		ans.resize(n+1);
		int l,r,cnt=0;
		for(int i=1;i<=n;i++)
			vis[i]=0;
		for(int i=1;i<=n;i++){
			int v=query(i-1,i-1);
			cnt++;
			if(v==1){
				l=r=i,ans[l]=0;
				break;
			}
		}
		pos[0]={l,r},vis[l]=1;
		int lst=1;
		for(int i=1;i<n;i++){
			if(lst>i){
				pos[i]={l+1,r-1};
				if(l+1==r-1)  vis[l+1]=1,ans[l+1]=i;
				continue;
			}
			int p=-1;
			for(int j=1;;j++){
				int L=l-j,R=r+j;
				if(L>0){
					cnt++;
					int v=query(L-1,r-1);
					if(v>i){
						p=L,lst=v;
						break;
					}
				}
				if(R<=n){
					cnt++;
					int v=query(l-1,R-1);
					if(v>i){
						p=R,lst=v;
						break;
					}
				}
			}
			pos[i]={p,p},vis[p]=1,ans[p]=i;
			l=min(l,p),r=max(r,p);
		}
		// cerr<<cnt<<'\n';
		s.clear();
		for(int i=1;i<=n;i++)
			if(!vis[i])  s.insert(i);
		for(int i=1;i<n;i++)
			if(pos[i].fi!=pos[i].se){
				auto p=s.lower_bound(pos[i].fi);
				vis[*p]=1,ans[*p]=i;
				s.erase(p);
			}
		for(int i=0;i<n;i++)
			ans[i]=ans[i+1];
		ans.resize(n);
		return ans;
	}
}
void init(int c,int t){
}
vector<int> perm(int n){
	return baoli::solve(n);
}
#undef ll
#undef ull
#undef pii
#undef pb
#undef fi
#undef se