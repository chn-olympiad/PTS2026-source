#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN=3e4+5;
int c,t,n;
mt19937 rd(time(0));
bool vis[MAXN];
int cur[MAXN];
vector<pair<int,int> > add[MAXN],del[MAXN];
vector<int> ans;
vector<pair<pair<int,int>,int> > vec;
void calc(){
	for(int i=0;i<n;i++){
		if(!vis[i]){
			vec.push_back({{1,n},i});
		}
	}
	// for(int i=0;i<vec.size();i++){
	// 	cerr<<vec[i].first.first<<" "<<vec[i].first.second<<" "<<vec[i].second<<"\n";
	// }
	set<pair<int,int> > st;
	for(int i=0;i<vec.size();i++){
		add[vec[i].first.first].push_back({vec[i].first.second,vec[i].second});
	}
	for(int i=1;i<=n;i++){
		for(int j=0;j<add[i].size();j++){
			st.insert(add[i][j]);
		}
		while(st.size()&&(*st.begin()).first<i){
			st.erase(st.begin());
		}
		if(st.size()){
			cur[i]=(*st.begin()).second;
			st.erase(st.begin());
		}
	}
	ans.clear();
	for(int i=1;i<=n;i++){
		ans.push_back(cur[i]);
	}
}
std::vector<int> perm(int x){
	n=x;
	vec.clear();
	for(int i=0;i<=n;i++){
		vis[i]=0;
		add[i].clear();
		del[i].clear();
	}
	int l=1,r=n,pos=0,cnt=0;
	if(9<=c&&c<=10){
		pos=1;
	}else{
		while(l<=r){
			int mid=l+r>>1;
			if(query(0,mid-1)){
				r=mid-1;
				pos=mid;
			}else{
				l=mid+1;
			}
			cnt++;
		}
	}
	// cerr<<cnt<<"\n";
	l=r=pos;
	vec.push_back({{pos,pos},0});
	int now=1;
	vis[0]=1;
	while(l!=1||r!=n){
		int op=0;
		if(l==1){
			op=1;
		}else if(r==n){
			op=0;
		}else{
			int x=rd();
			if(x%2){
				if(query(l-1,n-1)>now){
					op=1;
				}else{
					op=0;
				}
			}else{
				if(query(0,r-1)>now){
					op=0;
				}else{
					op=1;
				}
			}
		}
		// cerr<<now<<" "<<l<<" "<<r<<" "<<op<<"\n";
		int res=0;
		if(11<=c&&c<=12){
			res=now+1;
			if(op){
				r++;
			}else{
				l--;
			}
		}else{
			while(1){
				if(op){
					r++;
				}else{
					l--;
				}
				int t=query(l-1,r-1);
				if(t>now){
					res=t;
					break;
				}
			}
		}
		for(int i=now+1;i<res;i++){
			vec.push_back({{l,r},i});
			vis[i]=1;
		}
		if(op){
			vec.push_back({{r,r},now});
		}else{
			vec.push_back({{l,l},now});
		}
		vis[now]=1;
		now=res;
	}
	calc();
	return ans;
}
void init(int x,int y){
	c=x,t=y;
}