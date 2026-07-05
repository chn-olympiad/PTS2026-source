#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

//int query(int l,int r){
//	cout<<"? l: "<<l<<" r: "<<r<<'\n';
//	int x;
//	cin>>x;
//	return x;
//}
void init(int c, int t) {
    return;
}
const int N=3e4+10;
int res[N];
int search_zero(int n){
	int l=0,r=n-1;
	for(int mid;l<r;){
		mid=(l+r)>>1;
		if(query(l,mid)>0)
			r=mid;
		else
			l=mid+1;
	}	
	return r;
}
void solve1(int n){
	set<int> vis,poss;
	for(int i=0;i<n;i++){
		res[i]=-1;
		vis.insert(i);
		poss.insert(i);
	}
	int pos0=search_zero(n);
	int mnl=pos0,mxr=pos0;
	res[pos0]=0;
	vis.erase(0);
	poss.erase(pos0);
//	cout<<"fin\n";
	for(auto num:vis){
		bool fnd=0;	
		if(mnl==0&&mxr==n-1)
			break;
		for(int i=mxr,rg;i<n;i++){
			rg=query(mnl,i);
			if(rg>num){
				poss.erase(i);
				auto j=poss.lower_bound(mnl);
//				if(j==poss.end())
//					query(n+1,n+2);
				for(int rg_num=num+1;rg_num<rg;rg_num++){
					res[*j]=rg_num;
					vis.erase(rg_num);
					int evall=(*j);
					j++;
					poss.erase(evall);
//					cout<<"psize: "<<poss.size()<<" place: "<<*j<<" num: "<<rg_num<<'\n';
//					for(auto x:poss)
//						cout<<x<<" ";cout<<'\n';
//					if(j==poss.begin()){
//						cout<<"Bug\n";
//					}
					if(j==poss.end()){
						break;
					}
				}		
				res[i]=num;
				mxr=i;
				fnd=1;
				break;
			}
			else if(rg!=num)
				break;
		}
		if(!fnd){
			for(int i=mnl,rg;i>=0;i--){
				rg=query(i,mxr);
				if(rg>num){
					poss.erase(i);
					auto j=poss.lower_bound(i);
//					if(j==poss.end())
//					query(n+1,n+2);
					for(int rg_num=num+1;rg_num<rg;rg_num++){
						res[*j]=rg_num;
						vis.erase(rg_num);
						int evall=(*j);
						j++;
						poss.erase(evall);
					}
					res[i]=num;
					fnd=1;
					mnl=i;
					break;
				}
				else if(rg!=num)
					break;
			}
		}
//		for(int i=0;i<n;i++)
//			cout<<res[i]<<" ";cout<<endl;
	}
	vis.clear();
	for(int i=0;i<n;i++)
		vis.insert(i);
	for(int i=0;i<n;i++)
		if(res[i]!=-1)
			vis.erase(res[i]);
	int jx=0;
	for(auto i:vis){
		for(;res[jx]!=-1;jx++);
		res[jx]=i;
	}
}

std::vector<int> perm(int n) {
    solve1(n);
	vector<int> ans{};
	for(int i=0;i<n;i++)
		ans.push_back(res[i]);
	return ans;
}
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

0 1 10
1 5 6 7 3 4 0 8 9 2 
p: 0 1 2 3 4 5 6 7 8 9
   1 5 6 7 3 4 0 8 9 2 

0 1 10
4 9 1 2 3 5 0 7 6 8 
p: 0 1 2 3 4 5 6 7 8 9
   4 9 1 2 3 5 0 7 6 8 
0 1 10
9 7 5 3 1 0 2 4 6 8
p: 0 1 2 3 4 5 6 7 8 9
   9 7 5 3 1 0 2 4 6 8
*/
/*
0 1
6
4 2 3 5 0 1
*/
