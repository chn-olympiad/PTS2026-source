#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=3e4+10;
void init(int c, int t) {
    return;
}
map<int,int> mp[maxn];
int qry(int x,int y){
	if(y<x) return -1;
	
	if(mp[x].find(y)!=mp[x].end()) return mp[x][y];
	return mp[x][y]=query(x-1,y-1)+1;
}
int find1(int n){
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)>>1;
		if(qry(1,mid)!=1) r=mid;
		else l=mid+1;
	}return l;
}
int ans[maxn];
std::vector<int> perm(int n) {
	set<int> st;
	for(int i=1;i<=n;i++) mp[i].clear(),ans[i]=0,st.insert(i);
    int p1=find1(n);st.erase(p1);ans[p1]=1;
    int x=p1,y=p1;
    int lst=1;
    int zc=0,dr=0;
    while(x<=y){
		assert(x>=1&&y<=n);
		//cerr<<"now:"<<x<<' '<<y<<endl;
		int a=qry(x,y);
		if(a==n+1) break;
		int flg=0;
		if(mp[1].find(y)!=mp[1].end()){
			int c=qry(1,y);
			flg=(a==c);
		}else if(mp[x].find(n)!=mp[x].end()){
			int b=qry(x,n);
			flg=(a!=b);
		}else{
			if(dr==0){
				int c=qry(1,y);
				flg=(a==c);
				if(a==c) zc++;
			}else{
				int b=qry(x,n);
				flg=(a!=b);
				if(a==b) zc++;
			}
			if(zc>=2) dr^=1;
		}
		
		if(flg){
			int i;
			for(i=1;y+i<=n;i<<=1) if(qry(x,y+i)!=a) break;
			int l=y+i/2+1,r=min(y+i,n);
			while(l<r){
				int mid=(l+r)>>1;
				if(qry(x,mid)!=a) r=mid;
				else l=mid+1;
			}
			for(int o=lst+1;o<=a-1;o++){
				int p=*st.lower_bound(x);
				//cerr<<"opa1:"<<o<<' '<<p<<' '<<a<<endl;
				ans[p]=o;st.erase(p);
			}
			st.erase(l);
			ans[l]=a;
			y=l;
		}else{
			int i;
			for(i=1;x-i>=1;i<<=1) if(qry(x-i,y)!=a) break;
			int l=max(1,x-i),r=x-i/2-1;
			//cerr<<"lr:"<<l<<' '<<r<<endl;
			while(l<r){
				int mid=(l+r+1)>>1;
				if(qry(mid,y)!=a) l=mid;
				else r=mid-1;
			}
			for(int o=lst+1;o<=a-1;o++){
				int p=*st.lower_bound(x);
				//cerr<<"opa2:"<<o<<' '<<p<<' '<<a<<endl;
				ans[p]=o;st.erase(p);
			}
			st.erase(l);
			ans[l]=a;
			x=l;
		}
		lst=a;
	}
	for(int o=lst+1;o<=n;o++){
		int p=*st.begin();
		//cerr<<"op3:"<<o<<' '<<p<<endl;
		ans[p]=o;st.erase(p);
	}
	vector<int> res;
	for(int i=1;i<=n;i++) res.push_back(ans[i]-1);//,cerr<<ans[i]<<' 'cerr<<endl;
    return res;
}
