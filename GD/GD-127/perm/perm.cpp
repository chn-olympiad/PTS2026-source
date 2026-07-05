#include "perm.h"
#include<iostream>

void init(int c,int t){

}

const int N=3e4+10;

int vis[N],vidx,pos[N];

std::vector<int> perm(int n){
	vidx++;
	// std::cout<<n<<'\n';
	std::vector<int> res(n,-1),qry(n,-1); // left or eq 0: [i,n] right 0: [crp,i]
	qry[0]=n;
	int p0=-1;
	for(int i=1;i<n;i++){
		qry[i]=query(i,n-1);
		if(!qry[i]){
			qry[i]=-1;
			res[i-1]=0;
			p0=i-1;
			break;
		}
	}
	if(p0==-1)p0=n-1,qry[n-1]=1;
	for(int i=p0+1;i<n-1;i++){
		qry[i]=query(0,i);
	}
	if(p0!=n-1)qry[n-1]=n;
	for(int i=p0-1;~i;i--){
		if(qry[i]!=qry[i+1]){
			res[i]=qry[i+1];
			vis[res[i]]=vidx;
		}
	}
	int tmpr=query(0,p0);
	if(p0+1<n and qry[p0+1]>tmpr){
		res[p0+1]=tmpr;
		vis[tmpr]=vidx;
	}
	for(int i=p0+2;i<n;i++){
		if(qry[i]!=qry[i-1]){
			res[i]=qry[i-1];
			vis[res[i]]=vidx;
		}
	}
	for(int i=0;i<n;i++){
		if(~res[i])pos[res[i]]=i;
	}
	// for(int i=0;i<n;i++)std::cout<<res[i]<<" \n"[i==n-1];
	vis[0]=vidx;
	pos[0]=p0;
	res[p0]=0;
	for(int i=0,lb=p0,rb=p0,j,cl=p0,cr=p0,ptr=0;i<n;i++){
		if(vis[i]==vidx)continue;
		while(~cl and ~res[cl])cl--;
		while(cr<n and ~res[cr])cr++;
		while(cl<lb and cr>rb){
			while(ptr<n and vis[ptr]!=vidx)ptr++;
			if(ptr<n)lb=std::min(lb,pos[ptr]),rb=std::max(rb,pos[ptr]),ptr++;
			else lb=0,rb=n-1;
			// continue;
	// 		if(ptr<n)
	// for(int i=0;i<n;i++)std::cout<<res[i]<<" \n"[i==n-1];
		}
		vis[i]=vidx;
		if(cl>=lb)res[cl]=i,pos[i]=cl,cl--;
		else res[cr]=i,pos[i]=cr,cr++;
	}
	// for(int i=0;i<n;i++)std::cout<<res[i]<<" \n"[i==n-1];
	return res;
}
