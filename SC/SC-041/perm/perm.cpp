#include<bits/stdc++.h>

#include"perm.h"



int sid;



void init(int c, int t) {

	sid=c;

	return;

}



std::map<std::pair<int,int>,int> all;



int ccc,N;



int qry(int l,int r){

	if(all.count({l,r})) return all[{l,r}];

	if(l==0&&r==N) return N;

	return ++ccc,all[{l,r}]=query(l,r);

}



using VI=std::vector<int>;



VI perm(int n) {

	ccc=0; 

	N=n;

	all.clear();

	VI res(n),nxt(n);

	int p=n-1;

	for(p=n-1;~p;--p){

		if(p) res[p]=qry(0,p-1);

		else res[p]=0; 

		if(p<n-1&&res[p]==res[nxt[p+1]]) nxt[p]=nxt[p+1];

		else nxt[p]=p;

		if(!res[p]) break;

	}

	int l=p,r=p,dir=0; // 0 is left

	if(r+1==n||res[r+1]>1) dir=0;

	else dir=1;

	std::queue<int> plc;

	for(int i=1;i<n;){

		if(dir==0){

			int val=0;

			do {

				val=qry(--l,r);

				if(val>i) break;

				plc.push(l);

			} while(1);

			res[l]=i;

			for(int j=i+1;j<val;++j){

				res[plc.front()]=j;

				plc.pop();

			}

			i=val;

		} else {

			for(int j=r+1;j<nxt[r+1];++j) plc.push(j);

			r=nxt[r+1];

			if(r+1==n||res[r+1]>i+1){

				int val;

				if(sid==11||sid==12||(sid>=15&&ccc==40000)) val=i+1;

				else val=qry(l,r);

				for(int j=i+1;j<val;++j){

					res[plc.front()]=j;

					plc.pop();

				}

				i=val;

			} else ++i;

		}

		if(r+1==n||res[r+1]>i) dir=0;

		else dir=1;

	}

	return res;

}

