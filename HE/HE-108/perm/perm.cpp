#include<bits/stdc++.h>
#include "perm.h"
const int INF=0x3f3f3f3f;
int n,c,t;
void init(int c, int t) {
	return;}
int query(int l,int r);
std::vector<int> perm(int n) {
    std::vector<int>vc(n),tp(n); 
    int ans=0,last=INF,mex=INF;
    for(int i=0;i<n;i++){
    	last=mex;
    	mex=query(0,i);
    	if(last<mex)vc[i]=mex-1,tp[mex-1]=1;}
    for(int i=n-1;i>=0;i--){
    	last=mex;
    	mex=query(i,n-1);
    	if(last<mex)vc[i]=mex-1,tp[mex-1]=1;}
    int to1=0,to2=0;
    while(to1<n&&to2<n){
    	while(!vc[to1])to1++;
    	while(!tp[to2])to2++;
    	vc[to1]=to2;
    	to1++,to2++;
	}
    return vc;
}
//wo fu le zhe dou shen me wan yi
//wo bu yao AFO a a a a a a jiu ming 


//zhe qi shen le
//what should i do?
