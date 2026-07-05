#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t){
	return;
}
std::vector<int> perm(int n) {
	int pos;
	vector<int> res(n),unsureL,unsureR;
  for(int i=0;i<n;i++){
  	int x=query(i,i);
  	if(x){
  		res[i]=0;
  		pos=i;
  		break;
		}
	}
	int L=max(0,pos-1),R=min(n-1,pos+1),mex=1,paint=1;
	int lstL=L,lstR=R,RLe=pos,LRi=pos,x,y;

	while(paint!=n){
		while(1){
			if(mex==n) break;
			x=query(L,LRi);
			y=query(RLe,R);
			if(x==mex&&y==mex){
				if(!res[L]) unsureL.push_back(L);
				if(!res[R]) unsureR.push_back(R);
				if(L>=1)L--;
				if(R<n-1)R++;
			}else if(y!=mex){
				unsureL.clear();
				res[R]=mex;
				paint++;
				if(y>mex+1){
					for(int i=mex+1;i<y;i++){
						int k=unsureR.back();
						res[k]=i;paint++;
						unsureR.pop_back();
					}
				}
				L=lstL;lstR=R;
				if(R<n-1) lstR++;
				LRi=R;
				if(R<n-1) R++;
				mex=y;
				break;
			}else if(x!=mex){
				unsureR.clear();
				res[L]=mex;
				paint++;
				
				if(x>mex+1){
					for(int i=mex+1;i<x;i++){
						int k=unsureL.back();
						res[k]=i;paint++;
						unsureL.pop_back();
					}
				}
				R=lstR;
				lstL=L;
				if(L>=1) lstL--;
				RLe=L;
				if(L>=1) L--;
				mex=x;
				break;
			}
		}
	}
	return res;
}

