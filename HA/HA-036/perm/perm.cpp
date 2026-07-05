#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int C,T;
map<pair<int,int>,int> mp;
void init(int c,int t){
	C=c,T=t; 
    return;
}
/*int query(int l,int r){
	cout<<l<<" "<<r<<endl;
	int x;
	cin>>x;
	return x;
}*/
int ask(int l,int r,int n){
	if(l==0&&r==n-1) return n;
	if(!mp.count({l,r})) mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}
std::vector<int> perm(int n){
	vector<int> ans(n);
	mp.clear();
	if(9<=C&&C<=10){
		int now=1,lst=1;
		ans[0]=0;
		for(int i=1;i<n;i++){
			int x=ask(0,i,n);
			if(x>now){
				ans[i]=now++;
				for(;lst<=i-1;lst++){
					if(now>=x) break;
					else if(ans[lst]==0) ans[lst]=now++;
				}
			}
		}
		return ans;
	}
	int now=1;
	int l=0,r=n-1,p;
	while(l<=r){
		int mid=l+r>>1;
		if(ask(0,mid,n)>0) r=mid-1,p=mid;
		else l=mid+1;
	}
	l=r=p;
	cout<<p<<endl;
	ans[p]=0;
	while(now<n){
		int pd=0;
		if(l!=0){
			if(ask(0,r,n)>now) pd=-1;
		}
		else{
			if(ask(l,n-1,n)>now) pd=1; 
		}
		if(pd==-1){
			int x;
			while(l-1>=0&&(x=ask(l-1,r,n))<=now) l--;
			if(l-1>=0) l--;
			ans[l]=now++;
			for(int i=l;i<=r;i++){
				if(now>=x) break;
				else if(ans[i]==0&&i!=p) ans[i]=now++;
			}
		}
		else{
			int x;
			while(r+1<n&&(x=ask(l,r+1,n))<=now) r++;
			if(r+1<n) r++;
			ans[r]=now++;
			for(int i=r;i>=l;i--){
				if(now>=x) break;
				else if(ans[i]==0&&i!=p) ans[i]=now++;
			}
		}
	}
	for(int i=0;i<n;i++) cout<<ans[i]<<" ";
	return ans;
}
