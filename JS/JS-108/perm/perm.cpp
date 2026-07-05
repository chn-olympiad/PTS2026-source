#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
using pii=pair<int,int>;
int l[30009],r[30009];
pii p[30009];
vector<int> v;
struct node{int l,r,x;};
vector<node> vec;
priority_queue<pii,vector<pii>,greater<pii>> q;
void init(int c,int t){
	return;
}
pii calc(pii x,pii y){
	if(x.first<y.first)swap(x,y);
	return {x.first,min(x.second,y.second)};
}
vector<int> perm(int n){
	memset(l,-1,sizeof l);
	memset(r,-1,sizeof r);
	v.clear();vec.clear();
	while(q.size())q.pop();
	for(int i=0;i<n;i++)p[i]={0,n-1};
	for(int i=0;i<n;i++)v.push_back(-1);
	int shu=0,pos;
	l[n-1]=r[0]=n;
	for(int i=n-2;i>=0;i--){
		l[i]=query(0,i);
		if(l[i]==0){pos=i+1;break;}
	}
	v[pos]=0;p[0]={pos,pos};
	for(int i=pos+1;i<n;i++)if(l[i]!=l[i-1]){
		v[i]=l[i-1];p[l[i-1]]={i,i};
		for(int j=l[i-1]+1;j<l[i];j++)p[j]=calc(p[j],(pii){0,i-1});
		// if(l[i]-l[i-1]==2&&l[i-1]==l[i-2]&&l[i-2]!=l[i-3])v[i-1]=l[i-1]+1;
	}
	for(int i=1;i<=pos;i++)r[i]=query(i,n-1);
	for(int i=1;i<=pos;i++)if(r[i]!=r[i-1]){
		v[i-1]=r[i];p[r[i]]={i-1,i-1};
		for(int j=r[i]+1;j<r[i-1];j++)p[j]=calc(p[j],(pii){i,n-1});
		// if(r[i-1]-r[i]==2&&r[i]==r[i+1]&&r[i+1]!=r[i+2])v[i]=r[i]+1;
	}
	for(int i=0;i<l[pos];i++)p[i]=calc(p[i],{0,pos-1});
	for(int i=0;i<r[pos];i++)p[i]=calc(p[i],{pos+1,n-1});
	for(int i=0;i<n;i++)vec.push_back({p[i].first,p[i].second,i});
	sort(vec.begin(),vec.end(),[](node x,node y){return x.l<y.l;});
	for(int i=0;i<v.size();i++){
		while(shu<vec.size()&&vec[shu].l<=i)q.push({vec[shu].r,vec[shu].x}),shu++;
		while(q.size()&&q.top().first<i)q.pop();
		if(v[i]<0)v[i]=q.top().second,q.pop();
	}
	return v;
}