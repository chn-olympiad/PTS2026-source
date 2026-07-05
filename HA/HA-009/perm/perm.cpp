#include <set>
#include <queue>
#include <vector>
#include "perm.h"
#define mid (fl+fr)/2

void init(int c,int t){
	return;
}

std::vector<int> perm(int n){//this is mine ihateuuuuuuuuuu
	using namespace std;
	vector<int> rl,temp;//real list(which im going to submit)
	set<int> nl;//left nums didnt used
	queue<vector<int> > queu;//records
	rl.resize(n);
	for(int i=1;i<n;i++){
		nl.insert(i);
	}
	int lq=0,q=0;
	//find zero
	int fl=0,fr=n-1;
	while(fl!=fr){
		if(query(fl,mid)){
			fr=mid;
		}
		else{
			fl=mid+1;
		}
	}
	//found!
	int zr=fl;//will use right?
	//GETOUT!!!
	int ll,lr;//last left and last right
	lq=1;
	while(lq<n){
//		ll=fl,lr=fr;
//		while(fl>0){//left first because im male,,,(what
//			q=query(fl,fr);
//			if(q>lq){
//				rl[i]=lq;
//				nl.erase(lq);
//				lq=q;
//			}
//		}
//		fl=ll;//not in the left,go right.why i defined lr???
//		while(fr<n-1){//this is not gonna be triggered riight?
//			
//		}
		//holy i should go right because sp A
		ll=fl,lr=fr;
		while(fr<n-1){
			fr++;
			q=query(fl,fr);
			if(q>lq){
				//record here i think..
				temp={fl,fr,q};
				queu.push(temp);
				
				rl[fr]=lq;
				nl.erase(lq);
				lq=q;
				lr=fr;
			}
		}
		fr=lr;
		while(fl>0){//dont tell my you didnt found
			fl--;
			q=query(fl,fr);
			if(q>lq){
				//record here i think..
				temp={fl,fr,q};
				queu.push(temp);
				
				rl[fl]=lq;
				nl.erase(lq);
				lq=q;
				ll=fl;
			}
		}
		fl=ll;
		//yeaaaay?
	}
	
	while(!queu.empty()){
		auto now=queu.front();
		queu.pop();
		for(int i=now[0]+1;i<now[1];i++){
			if(!rl[i] && i!=zr) {
				if(*nl.begin()>now[2]) break;
				rl[i]=*nl.begin();
				nl.erase(*nl.begin());
			}
		}
	}
	for(int i=0;i<n;i++){
		if(!rl[i] && i!=zr) {
			rl[i]=*nl.begin();
			nl.erase(*nl.begin());
		}
	}
 //no you cant fill number like this TwT
	//fixed with records em
	
	//sp A
//	for(int i=0;i<n;i++){
//		q=query(0,i);
//		if(q>lq) {
//			rl[i]=lq;
//			nl.erase(lq);
//			lq=q;
//		}
//	}
//	for(int i=1;i<n;i++){
//		if(!rl[i]) {
//			rl[i]=*nl.begin();
//			nl.erase(*nl.begin());
//		}
//	} 
	return rl; 
}
