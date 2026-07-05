#include "perm.h"
//#include<iostream>
//#include<time.h>
//using namespace std;
namespace bigeast{
int a[30010] ;
int cc,nn;
int nowl,nowr,qlr;
int find_on_right(int askl,int fl,int fr,int k){
	int l=fl,r=fr,mid;
	while(l<r){
		mid=(l+r)>>1;
		if(query(askl,mid)>k){
			r=mid;
		}
		else{
			l=mid+1;
		}
	}
	return l;
}

int find_on_left(int askr,int fl,int fr,int k){
	int l=fl,r=fr,mid;
	while(l<r){
		mid=(l+r+1)>>1;
		if(query(mid,askr)>k){
			l=mid;
		}
		else{
			r=mid-1;
		}
	}
	return l;
}
int find_num(int k){//find a number
	if(qlr>k){
		return -1;//in known lr
	}
	if(query(nowl,nn-1)>k){//on right
//	cout<<"right\n";
		nowr=find_on_right(nowl,nowr+1,nn-1,k);
		qlr=query(nowl,nowr);
		return nowr;
	}
	else{//on left
//	cout<<"left\n";
		nowl=find_on_left(nowr,0,nowl-1,k);
		qlr=query(nowl,nowr);
		return nowl;
	}
}
void init(int c, int t) {
	cc=c;
    return;
}
std::vector<int> perm(int n) {
//	time_t start=time(0);
	nn=n;
	for(int i=0;i<n;++i) a[i]=-1;//init
	
	int p0;
	if(cc==10 || cc==9) p0=0;
	else p0=find_on_right(0,0,nn-1,0);
	int p1;
	if(!(p0==nn-1) && (p0==0 || query(p0,nn-1)>1)){
		p1=find_on_right(p0,p0+1,nn-1,1);
	}
	else{
		p1=find_on_left(p0,0,p0-1,1);
	}
	a[p0]=0;
	a[p1]=1;//find position of 0 and 1
	nowl=std::min(p0,p1);
	nowr=std::max(p0,p1);
	qlr=query(nowl,nowr);//init original l&r
//	std::cout<<p0<<' '<<p1<<endl;
	
	for(int i=2;i<n;++i){
//		cout<<i<<"-------\n";
		int pos=find_num(i);//find num
//		std::cout<<i<<' '<<pos<<endl;
		if(pos==-1){
			for(int j=nowl+1;j<nowr;++j){//in known lr,so find a empty pot to put
				if(a[j]==-1){
					a[j]=i;
					break;
				} 
			}
		}
		else{
			a[pos]=i;
		}
//		for(int i=0;i<n;++i)cout<<a[i]<<' ';
//		cout<<endl;
	}
	
	std::vector<int> retur;
	for(int i=0;i<n;++i) retur.push_back(a[i]);
//	time_t end=time(0);
//	cout<<"use time:"<<end-start<<endl;
//	std::cout<<a[i]<<' ';
	return retur;
}	
}
void init(int c, int t) {
	bigeast::init(c,t);
}
std::vector<int> perm(int n) {
	return bigeast::perm(n);
}	
