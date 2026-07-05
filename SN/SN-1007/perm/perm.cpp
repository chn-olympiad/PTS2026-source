//cfl422 f931k
#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define endl "\n"
#define fir first
#define sec second
#define pb push_back
#define mkp make_pair
#define sz(s) (ll)(s.size())
#define all(v) v.begin(),v.end()
#define strep(i,s) for(int i=0;i<sz(s);i++)
#define streps(i,s) for(auto i:s)
#define fastread ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
typedef pair<ll,ll> pl;
int c;
void init(int c,int t){
	::c=c;
}
const int maxn=102;
map<ll,int> mp;
const ll N=1000000;
int get(int l,int r){
	if(mp.count(1ll*l*N+r)) return mp[l*N+r];
	return mp[l*N+r]=query(l,r);
}
std::vector<int> perm(int n){
	vector<int> ans(n);
	if(c>=9&&c<=10){
		ans[0]=0;
		int las=0;
		stack<int> q;
		for(int i=1;i<n;i++){
			int z=query(0,i)-1;
			q.push(i);
			if(z>las){
				int zz=las+1;
//				int j;
				for(;zz<=z&&!q.empty();zz++){
					ans[q.top()]=zz;
//					cout<<i<<" "<<q.top()<<" "<<z<<" "<<zz<<endl;
					q.pop();
				}
				las=z;
			}
		}
		int zz=las+1;
		while(!q.empty()){
			ans[q.top()]=zz++;
			q.pop();
		}
		return ans;
	}
	else if (c>=11&&c<=12){
		int l=0,r=n-1;
		while(l<r){
			int ge=query(l+1,r);
			if(ge!=(r-l)){
				ans[r]=r-l;
				r--;
//				cout<<l<<" "<<r<<"!\n";
			}
			else{
				ans[l]=r-l;
				l++;
//				cout<<l<<"!"<<r<<" \n";
			}
		}
		return ans;
	}
	else{
		int mid=-1;
		stack<int> q;
		for(int step=(1<<15);step>0;step>>=1){
			if(mid+step<n&&get(0,mid+step)==0)
				mid+=step;
		}
		mid++;
		int l=mid,r=mid;
		int las=0;
		while(l>0){
			l--;
			int z=get(l,r)-1;
			q.push(l);
			if(z>las){
				int zz=las+1;
//				int j;
				for(;zz<=z&&!q.empty();zz++){
					ans[q.top()]=zz;
//					cout<<i<<" "<<q.top()<<" "<<z<<" "<<zz<<endl;
					q.pop();
				}
				las=z;
			}
		}
//		r=0;
		while(r<n-1){
			r++;
			int z=get(l,r)-1;
			if(!ans[r]&&r!=mid) q.push(r);
			if(z>las){
				int zz=las+1;
//				int j;
				for(;zz<=z&&!q.empty();zz++){
					ans[q.top()]=zz;
//					cout<<i<<" "<<q.top()<<" "<<z<<" "<<zz<<endl;
					q.pop();
				}
				las=z;
			}
		}
		int zz=las+1;
		while(!q.empty()){
			ans[q.top()]=zz++;
			q.pop();
		}
//		for(int i=0;i<n;i++) cout<<ans[i]<<" ";
//		cout<<endl;
		return ans;
	}
}
/*
0 1
6
4 2 3 5 0 1
*/
