#include "perm.h"
#include<cstring>
#include<queue>
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	vector<int> ans;
	for(int i=0;i<n;i++) ans.push_back(-1);
    int lst=n,p=0;
    bool f[30005];
    priority_queue<pair<int,int>,vector<pair<int,int> >,greater<pair<int,int> > > Q;
    memset(f,0,sizeof(f));
    for(int i=1;i<=n-1;i++){
		int qur=query(i,n-1);
		if(qur<lst){
			ans[i-1]=qur;
			lst=qur;
			f[qur]=1;
			Q.push(make_pair(qur,i-1));
		}
		if(qur==0){p=i-1;break;}
	}
	lst=n;
	for(int i=n-2;i>=p;i--){
		int qur=query(0,i);
		if(qur<lst){
			ans[i+1]=qur;
			lst=qur;
			f[qur]=1;
			Q.push(make_pair(qur,i+1));
		}
	}
	int lb=p,rb=p,pos=0;Q.pop();
	while(!Q.empty()){
		int tar=Q.top().second;Q.pop();
		while(rb<tar-1){
			rb++;
			while(pos<n&&f[pos]==1) pos++;
			if(pos<n){ans[rb]=pos;pos++;}	
		}
		if(rb==tar-1) rb=tar;
		while(lb>tar+1){
			lb--;
			while(pos<n&&f[pos]==1) pos++;
			if(pos<n){ans[lb]=pos;pos++;}
		}
		if(lb==tar+1) lb=tar;
	}
	return ans;
}
