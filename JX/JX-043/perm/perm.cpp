#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
map<pair<int,int>,int> mp;

vector<pair<int,int>> zero;
int Find(int l,int r){
	if(l>r) swap(l,r);
	if(mp.find(make_pair(l,r))!=mp.end() and mp[make_pair(l,r)]!=-1){
		return mp[make_pair(l,r)];
	}
	int res=query(l-1,r-1);
	mp[make_pair(l,r)]=res;
	zero.push_back(make_pair(l,r));
	return res;
}
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	vector<int> v;
	queue<int> wait;
	vector<int> ans(n+1,-1);
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)>>1;
		if(Find(l,mid)==0){
			l=mid+1;
		}else{
			r=mid;
		}
	}
	int pos0=l;
	if(Find(pos0,n)<=1){
		l=1;
		r=pos0-1;
		while(l<r){
			int mid=(l+r+1)>>1;
			if(Find(mid,pos0)<=1){
				r=mid-1;
			}else{
				l=mid;
			}
		}
	}else{
		l=pos0+1;
		r=n;
		while(l<r){
			int mid=(l+r)>>1;
			if(Find(mid,pos0)<=1){
				l=mid+1;
			}else{
				r=mid;
			}
		}
	}
	int pos1=l;
	//cout<<"1 is at pos "<<pos1<<"\n";
	int bet=Find(pos0,pos1);
	
	int nowlft=min(pos0,pos1);
	int nowrgh=max(pos0,pos1);
	for(int i=2;i<bet;i++) ans[nowlft+i-1]=i;
	ans[pos0]=0,ans[pos1]=1;
	
	for(int i=nowlft;i<=nowrgh;i++){
		if(ans[i]==-1) wait.push(i);
	}
	
	for(int i=bet;i<n;i++){
		int lft=Find(1,nowrgh);
		int rgh=Find(nowlft,n);
		if(lft>i and rgh>i){
			v.push_back(i);
			continue;
		}
		if(lft>i){
			l=1;
			r=nowlft-1;
			while(l<r){
				int mid=(l+r+1)>>1;
				if(Find(mid,nowrgh)<=i){
					r=mid-1;
				}else{
					l=mid;
				}
			}
			ans[l]=i;
			for(int j=l;j<nowlft;j++){
				if(ans[j]==-1) wait.push(j);
			}
			nowlft=l;
		}else{
			l=nowrgh+1;
			r=n;
			while(l<r){
				int mid=(l+r)>>1;
				if(Find(mid,nowlft)<=i){
					l=mid+1;
				}else{
					r=mid;
				}
			}
			ans[l]=i;
			for(int j=nowrgh+1;j<=l;j++){
				if(ans[j]==-1) wait.push(j);
			}
			nowrgh=l;
		}
		//cout<<i<<" is at pos "<<l<<"\n";
	}
	for(int i:v){
		//cout<<wait.front()<<"\n";
		ans[wait.front()]=i;
		wait.pop();
	}
	vector<int> Snoozing_QwQ;
	for(int i=1;i<=n;i++) Snoozing_QwQ.push_back(ans[i]);
	for(pair<int,int> pii : zero){
		mp[pii]=-1;
	}
	zero.clear();
	return Snoozing_QwQ;
}
