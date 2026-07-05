#include<bits/stdc++.h>
#include "perm.h"	
//#define fst ios::sync_with_stdio(0),cin.tie(),cout.tie();
//#define int long long
//#define endl '\n'
//using namespace std;
//const int N = 1e5+10 ;
std::set<int>s;
void init(int c,int t){
	return;
}
std::vector<int>perm(int n){
	s.clear();
	std::vector<int>r(n+5);
	for(int i=1;i<=n/2;i++){
		std::cout<<i;
		int w1=query(i,n-i);
//		std::cout<<"query1:"<<i<<' '<<n-i<<std::endl;
//		int w1;std::cin>>w1;
		if(s.find(w1)==s.end()) s.insert(w1);
		else{
			while(1){
				if(s.find(w1)==s.end()){
					s.insert(w1);
					break;
				} 
				else w1++;
			}
		}
		int w2=query(i-1,n-i+1);
//		std::cout<<"query2:"<<i-1<<i-n+1<<std::endl;
//		int w2;std::cin>>w2;  
		if(s.find(w2)==s.end()) s.insert(w2);
		else{
			while(1){
				if(s.find(w2)==s.end()){
					s.insert(w2);
					break;
				} 
				else w2++;
			}
		}
		r[n-i]=w2;
		r[i-1]=w1;	
	}
	if(n%2==1){
		int cnt=0;
		while(1){
			if(s.find(cnt)==s.end()){
				r[n/2]=cnt;
				break;
			} 
			else cnt++;
		}
	}
	return r;
}
//signed main(){
//	//	freopen("perm1.in","r",stdin);
//	//	freopen("perm.out","w",stdout);
//	//	fst
//
//	int n;
//	std::cin>>n;
//	std::vector<int>ans=perm(n);
//	for(int i=0;i<n;i++) std::cout<<ans[i]<<' ';
//	return 0;
//} 

// TeamA$2026SX_Day2*AC~
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
//g++ grader.cpp template_perm.cpp -o perm -std=gnu++14 -O2 -static
