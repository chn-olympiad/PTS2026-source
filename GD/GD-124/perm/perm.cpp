#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C;
void init(int c, int t) {
    C = c;
	return;
}
void print(vector<int> &v){
	for(int i : v) cerr<<i<<" ";
	cerr<<'\n';
}
vector<int> perm(int n) {
	if(C >= 9 && C <= 10){
//		cerr<<"!!!\n";
		int last = 1;
		vector<int> res(n);
		deque<int> pos;
		for(int i=1;i<n;i++){
			int x = query(0,i);
			if(x == last){
				pos.push_back(i);
			}else{
				res[i] = last;
				for(int j=last + 1;j<=x - 1;j++){
					res[pos.front()] = j;
					pos.pop_front();
				}
			}
			last = x;
		}
	/*	for(int i : res){
			cout<<i<<" ";
		}
		cout<<'\n';
		return res;	*/
		return res;
	}
	int l = 0,r = n - 1;
	while(l < r){
		int mid = l + r >> 1;
		if(query(l,mid) == 0) l = mid + 1;
		else r = mid;
	}
	int x = 0;
	vector<int> res(n,-1);
	res[l] = 0;
	int ml = l,mr = l;
	int last = 1;
	deque<int> pos;
	while(last < n){
//		cerr<<last<<'\n';
		while(!pos.empty() && pos.front() <= ml) pos.pop_front();
		for(int i=mr + 1;i<n;i++){
			if(res[i] != -1) continue;
			int x = query(ml,i);
			if(x == last){
				if(res[i] == -1)
					pos.push_back(i);
			}else{
				res[i] = last;
				mr = i;
				for(int j=last + 1;j<=x - 1;j++){
					res[pos.front()] = j;
					pos.pop_front();
				}
			}
			last = x;
		}
/*		for(int i : res){
			cerr<<i<<" ";
		}
		cerr<<'\n';*/
		while(!pos.empty() && pos.back() >= mr) pos.pop_back();
		for(int i=ml - 1;i>=0;i--){
/*			cerr<<"!!! ";
			for(int i : pos){
				cerr<<i<<" ";
			}
			cerr<<"\n";
			cout<<"%%% ";
			for(int i : res){
				cerr<<i<<" ";
			}
			cerr<<'\n';*/ 
			if(res[i] != -1) continue;
			int x = query(i,mr);
			if(x == last){
				pos.push_front(i);
			}else{
				res[i] = last;
				ml = i;
//				cerr<<pos.size()<<" "<<last<<" "<<x<<"!@@\n";
				for(int j=last + 1;j<=x - 1;j++){
//					if(pos.empty()){
//						cout<<"?????\n";
//					}
					res[pos.front()] = j;
					pos.pop_front();
				}
			}
			last = x;
			
		}
//		cerr<<"OK\n";
	}
//		cerr<<"!!! "<<last<<'\n';
/*		for(int i=last;i<n;i++){
			res[pos.back()] = i;
			pos.pop_back();
		} */
/*	vector<int> res(n);
	int last = 0;
	for(int i=0;i<n;i++){
		int x = query(0,i);
		if(x != last){
			res[i] = last;
		}
		last = x;
	}
	last = 0;
	for(int i=n - 1;i>0;i--){
		int x = query(i,n - 1);
		if(x != last){
			res[i] = last;
		}
		last = x;
	}*/
//	print(res);
	return res;
}
/*
0 1
8
4 5 2 1 6 0 3 7

0 1
100
83 35 5 69 78 25 48 30 24 6 49 12 99 50 38 51 81 34 42 29 26 59 23 20 56 62 68 15 87 11 52 3 53 40 44 98 4 55 84 79 96 95 71 31 0 45 14 77 36 67 82 72 9 97 10 89 47 1 61 90 93 8 65 2 16 70 94 28 18 21 46 73 22 43 92 58 39 19 33 63 32 57 60 64 88 37 75 85 74 86 13 66 41 7 76 17 80 91 54 27

*/
