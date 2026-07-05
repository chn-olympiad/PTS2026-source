#include <bits/stdc++.h>
#include "perm.h"
//using namespace std;
int pre[31415],lst[31415],bkt[31415];
struct blk{
	int len,mn,bgn;
};
bool cmp(blk x,blk y){
	return x.mn>y.mn;
}
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	for(int i=0;i<n;++i) bkt[i]=pre[i]=lst[i]=0;
	std::vector<int> vc;
	vc.resize(n);
	for(int i=0;i<n;++i) vc[i]=-1;
	bool flag=true;
	int pos=0;
	for(int i=0;i<n-1;++i){
		pre[i]=flag?query(i+1,n-1):0;
		if(pre[i]==0){
			flag=false;
			pos=i;
		}
	}
	for(int i=n-1;i;--i){
		lst[i]=i>pos?query(0,i-1):0;
	}
	pre[n-1]=std::min(pre[n-2],lst[n-1]);
	lst[0]=std::min(pre[0],lst[1]);
	vc[0]=pre[0];
	bkt[vc[0]]=bkt[vc[n-1]]=1;
	vc[n-1]=lst[n-1];
	for(int i=1;i<n-1;++i){
		if(pre[i]!=pre[i-1]) vc[i]=pre[i];
		if(lst[i]!=lst[i+1]) vc[i]=lst[i];
		if(vc[i]>-1) bkt[vc[i]]=1;
	}
	std::vector<blk> b;
	blk B;
	B.len=B.mn=B.bgn=0;
	for(int i=1;i<n-1;++i){
		if(vc[i]==-1){
			++B.len;
			if(vc[i-1]!=-1){
				B.bgn=i-1;
				B.mn=vc[i-1];
			}
		}
		if(vc[i]!=-1){
			if(vc[i-1]==-1){
				B.mn=std::max(B.mn,vc[i]);
				b.push_back(B);
			}
			B.len=B.mn=B.bgn=0;
		}
	}
	std::sort(b.begin(),b.end(),cmp);
	for(int i=0,now=n-1;i<b.size();++i){
		while(bkt[now]&&now>0) --now;
		for(int j=1;j<=b[i].len;++j){
			vc[b[i].bgn+j]=now;
			bkt[now]=1;
			//--now;
			while(bkt[now]&&now>0) --now;
		}
	}
	return vc;
}
//So Y cant I run the executable file?
//I've followed all the directions on the PDF!!!:(
//There's neither warning nor error on the Terminal.
//So it cant be CE,maybe RE or even UKE.
//Maybe its because of this *holy* computer system?
//Or because of me?
//Probably 100->0!!!
//Man!What can I say?
//See you again...Next year.
