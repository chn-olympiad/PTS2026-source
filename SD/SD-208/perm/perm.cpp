#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
bool vis[30005];
vector<int> perm(int n){
	vector<int> v;
	vector<int> anss;
	vector<int> rt;
	set<int> pos;
	memset(vis,0,sizeof vis);
	anss.clear();
	pos.clear();
	for(int i=1;i<=30005;i++) v.push_back(0),pos.insert(i);
	int l=1,r=n;
	for(int i=0;i<=n+1;i++) vis[i]=0;
	int u;
	while(l<r){
		int mid=(l+r)/2;
		if(query(l-1,mid-1)!=0){
			r=mid;
		}
		else {
			l=mid+1;
		}
		cout<<endl;
	}
	v[l]=1;
	vis[1]=1;
	pos.erase(l);
	int cnt=1;
	for(int i=1;i<n;i++){
		int ll,rr;
		if(l==1){
			ll=r;
			for(int j=20;j>=0;j--){
				if(ll+(1<<j)>n) continue;
				if(query(l-1,ll+(1<<j)-1)==i){
					ll+=(1<<j);
				}
			}
			if(query(l-1,ll-1)==i)ll++;
		}
		else if(r==n){
			ll=l;
			for(int j=20;j>=0;j--){
				if(ll-(1<<j)<1) continue;
				if(query(ll-(1<<j)-1,r-1)==i){
					ll-=(1<<j);
				}
			}
			if(query(ll-1,r-1)==i)ll--;
		}
		else {
			if(query(0,r-1)==i){
				ll=r;
				for(int j=20;j>=0;j--){
					if(ll+(1<<j)>n) continue;
					if(query(l-1,ll+(1<<j)-1)==i){
						ll+=(1<<j);
					}
				}
				if(query(l-1,ll-1)==i)ll++;
			}
			else {
				ll=l;
				for(int j=20;j>=0;j--){
					if(ll-(1ll<<j)<1) continue;
					if(query(ll-(1<<j)-1,r-1)==i){
						ll-=(1<<j);
					}
				}
				if(query(ll-1,r-1)==i)ll--;
			}
		}
		v[ll]=i+1;
		pos.erase(ll);
		vis[i+1]=1;
		cnt=1;
		if(ll>r){
		    int ed=query(l-1,ll-1);
			for(auto j=pos.lower_bound(l);j!=pos.end()&&cnt-1<ed&&*j<=ll;j++){
				if(v[*j]) continue;
				while(1){
					if(vis[cnt]) cnt++;
					else break;
				}if(cnt-1==ed) break;
				v[*j]=cnt;
				vis[cnt]=1;
				rt.push_back(*j);
			}
			r=ll;
			i=ed-1;
		}
		else {
			int ed=query(ll-1,r-1);
			for(auto j=pos.lower_bound(ll);j!=pos.end()&&cnt-1<ed&&*j<=r;j++){
				if(v[*j]) continue;
				while(1){
					if(vis[cnt]) cnt++;
					else break;
				}if(cnt-1==ed) break;
				v[*j]=cnt;
				vis[cnt]=1;
				rt.push_back(*j);
			}
			l=ll;
			i=ed-1;
		}for(auto j:rt) pos.erase(j);
		rt.clear();
	}
	cnt=n;
	for(int i=1;i<=n;i++){
		if(v[i]==0){
			while(vis[cnt]) cnt--;
			v[i]=cnt;
			cnt--;
		}
	}
	for(int i=1;i<=n;i++) {
		anss.push_back(v[i]-1);
	}
	return anss;
}
void init(int c,int t){
	return ;
}
