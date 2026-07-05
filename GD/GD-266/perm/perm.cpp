#include <bits/stdc++.h>
using namespace std;
#include "perm.h"
stack<int> a;
int n;
map<int,int> mp[30010];
vector<int> ans;
void init(int c, int t) {
	return;
}
std::vector<int> perm(int n){
	ans.resize(n);
	for(int i=0;i<n;i++) mp[i].clear();
	while(!a.empty()) a.pop();
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)>>1;
		int t=mp[l-1].count(mid-1)?mp[l-1][mid-1]:mp[l-1][mid-1]=query(l-1,mid-1);
		if(t) r=mid;
		else l=mid+1;
	}
	ans[r-1]=0;int L=r,R=r;
	for(int i=1;i<n;){
//		cout<<i<<":\n";
		if(L==1&&R==n){
			while(i<n){
				ans[a.top()-1]=i;
				i++;a.pop();
			}
			break;
		}
		int ss=0;
		if(R==n) ss=n;
		else if(L==1) ss=0;
		else ss=mp[0][R-1]?mp[0][R-1]:mp[0][R-1]=query(0,R-1);
		if(ss>i){
			int l=0,r=L,ret;
			while(l+1<r){
				int mid=(l+r)>>1;
				int p=mp[mid-1].count(R-1)?mp[mid-1][R-1]:mp[mid-1][R-1]=query(mid-1,R-1);
				if(p>i) l=mid,ret=p;
				else r=mid;
			}
			ans[l-1]=i;
//			cout<<l-1<<' '<<i<<'\n';
			for(int j=l+1;j<L;j++) a.push(j);
			for(int j=i+1;j<ret;j++){
				ans[a.top()-1]=j;
//				cout<<a.top()-1<<' '<<j<<'\n';
				a.pop();
			}
			i=ret;L=l;
		}else{
			int l=R,r=n+1,ret;
			while(l+1<r){
				int mid=(l+r)>>1;
//				cout<<"CHECK:"<<l<<' '<<r<<'\n';
				int p=mp[L-1].count(mid-1)?mp[L-1][mid-1]:mp[L-1][mid-1]=query(L-1,mid-1);
				if(p>i) r=mid,ret=p;
				else l=mid;
			}
			ans[r-1]=i;
//			cout<<r-1<<' '<<i<<'\n';
			for(int j=R+1;j<r;j++) a.push(j);
			for(int j=i+1;j<ret;j++){
				ans[a.top()-1]=j;
//				cout<<a.top()-1<<' '<<j<<'\n';
				a.pop(); 
			}
			i=ret;R=r;
		}
	}
	return ans; 
}
//int query(int l,int r){
//	cerr<<l<<" "<<r<<'\n';
//	if(l==0&&r==n-1) return n;
//	int x;cin>>x;
//	return x;
//}
//int main(){
//	cin>>n;
//	ans.resize(n);
//	while(!a.empty()) a.pop();
//	for(int i=1;i<=n;i++) a.emplace(i);
//	int l=1,r=n;
//	while(l<r){
//		int mid=(l+r)>>1;
//		if(query(l-1,mid-1)) r=mid;
//		else l=mid+1;
//	}
//	ans[r-1]=0;int L=r,R=r;
//	for(int i=1;i<n;){
//		cout<<i<<":\n";
//		if(L==1&&R==n){
//			while(i<n){
//				ans[a.top()-1]=i;
//				i++;a.pop();
//			}
//			break;
//		}
//		int ss=0;
//		if(R==n) ss=n;
//		else if(L==1) ss=0;
//		else ss=query(0,R-1);
//		if(ss>i){
//			int l=0,r=L,ret;
//			while(l+1<r){
//				int mid=(l+r)>>1;
//				int p=query(mid-1,R-1);
//				if(p>i) l=mid,ret=p;
//				else r=mid;
//			}
//			ans[l-1]=i;
////			cout<<l-1<<' '<<i<<'\n';
//			for(int j=l+1;j<L;j++) a.push(j);
//			for(int j=i+1;j<ret;j++){
//				ans[a.top()-1]=j;
////				cout<<a.top()-1<<' '<<j<<'\n';
//				a.pop();
//			}
//			i=ret;L=l;
//		}else{
//			int l=R,r=n+1,ret;
//			while(l+1<r){
//				int mid=(l+r)>>1;
////				cout<<"CHECK:"<<l<<' '<<r<<'\n';
//				int p=query(L-1,mid-1);
//				if(p>i) r=mid,ret=p;
//				else l=mid;
//			}
//			ans[r-1]=i;
////			cout<<r-1<<' '<<i<<'\n';
//			for(int j=R+1;j<r;j++) a.push(j);
//			for(int j=i+1;j<ret;j++){
//				ans[a.top()-1]=j;
////				cout<<a.top()-1<<' '<<j<<'\n';
//				a.pop();
//			}
//			i=ret;R=r;
//		}
//	}
////	for(int i=0;i<n;i++) cout<<ans[i]<<' ';
//}
