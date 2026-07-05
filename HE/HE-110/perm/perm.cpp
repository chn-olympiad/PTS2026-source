//#include"grader.cpp"
#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
constexpr int N=3e4+1;
int Id,T;
void init(int c,int t){
	Id=c,T=t;
    return;
}
vector<int>perm(int n){
	vector<int>p(n,-1),vis(n,0),pos(n,-1),reses;/*
	if(Id==9||Id==10){
		p[0]=0,vis[0]=1;
		for(int i=1,lstres=1;i<n;i++){
			int res=query(0,i);
			if(res!=lstres)
				p[i]=lstres,vis[lstres]=1,lstres=res;
		}
		for(int i=0,j=0;i<n;i++){
			if(p[i]!=-1)
				continue;
			while(vis[j])
				j++;
			p[i]=j,vis[j]=1;
		}
		return p;
	}*/
	for(int i=1,lstres=n;i<n;i++){
		int res=query(i,n-1);
		if(res!=lstres){
			p[i-1]=res;
			vis[res]=1,pos[res]=i-1;
			lstres=res;
		}
		if(!res)
			break;
	}
	for(int i=pos[0]+1,lstres=query(0,pos[0]);i<n;i++){
		int res=(i==n-1?n:query(0,i));
		if(res!=lstres){
			p[i]=lstres;
			vis[lstres]=1,pos[lstres]=i;
			lstres=res;
		}
	}
	int l=pos[0],r=pos[0];
	for(int i=1,j=0;i<n;i++){
		if(pos[i]==-1)
			continue;
		if(pos[i]<l){
			for(int k=l-1;k>=pos[i];k--){
				if(p[k]!=-1)
					continue;
				while(vis[j])
					j++;
				p[k]=j,vis[j]=1;
			}
			l=pos[i];
		}
		else if(r<pos[i]){
			for(int k=r+1;k<=pos[i];k++){
				if(p[k]!=-1)
					continue;
				while(vis[j])
					j++;
				p[k]=j,vis[j]=1;
			}
			r=pos[i];
		}/*
		else
			assert(0);*/
//		cerr<<j<<' ';
	}
//	cerr<<pos[72]<<'\n';
//	assert(l==0||r==n-1);
/*
	for(auto q:p)
		cerr<<q<<' ';
	cerr<<'\n';*/
    return p;
}
