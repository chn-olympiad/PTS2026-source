#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
void init(int c,int t){
	return ;
}
vector<int> perm(int n){
	vector<int>res(n),v(n),t(n);
	for(int i=0;i<n;i++){
		res[i]=-1;
	}
	priority_queue<pair<int,int>>q;
	res[0]=query(1,n-1);
	res[n-1]=query(0,n-2);
	v[0]=v[n-1]=1;
	q.push(make_pair(-res[0],0));
	q.push(make_pair(-res[n-1],n-1));
	int c=2,p=q.top().second;
	q.pop();
	while(c<n){
		int g=0;
		if(res[p]!=-1){
			if(res[p]==0){
				g=1;
			}
		}else{
			g=query(p,p);
			if(g==1){
				c++;
				res[p]=0;
				if(!v[p]){
					q.push(make_pair(-res[p],p));
					v[p]=1;
				}
			}
		}
		for(int i=p-1;i>=0;i--){
			int h=g;
			if(res[i]==g||res[i]==-1){
				h=query(i,p);	
			}
			if(h!=g&&res[i]==-1){
				res[i]=g;
				c++;
				if(!v[i]){
					q.push(make_pair(-res[i],i));
					v[i]=1;
				}
				g=h;
			}
			if(c==n)break;
		}
		if(c==n)break;
		for(int i=p+1;i<n;i++){
			int h=g;
			if(res[i]==g||res[i]==-1){
				h=query(p,i);	
			}
			if(h!=g&&res[i]==-1){
				res[i]=g;
				c++;
				if(!v[i]){
					q.push(make_pair(-res[i],i));
					v[i]=1;
				}
				g=h;
			}
			if(c==n)break;
		}
		if(c==n)break;
		p=-1;
		if(!q.empty()){
			p=q.top().second;
			q.pop();
		}else{
			for(int i=0;i<n;i++){
				if(!v[i]){
					p=i;
					v[i]=1;
					break;
				}
			}
		}
		if(p==-1){
			break;
		}
	}
	for(int i=0;i<n;i++){
		if(res[i]!=-1){
			t[res[i]]=1;
		}
	}
	for(int i=0,k=0;i<n;i++){
		if(res[i]==-1){
			while(t[k]==1){
				k++;
			}
			res[i]=k;
			t[k]=1;
		}
	}
	return res;
}
