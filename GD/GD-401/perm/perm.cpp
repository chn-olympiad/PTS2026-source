#include "perm.h"

#include<bits/stdc++.h>
using namespace std;

void init(int c,int t){}

vector<int> perm(int n){
	vector<bool> is_sure(n+3),vis(n+3);
	vector<int> mi_val(n+3,n-1),ans(n);
	int mi_pos=n-1,pt_pos=0,lst_mi=n;
	//the mex of the overall permutation is n-1
	//to begin with, query [0,n-2] ans set mi_pos to n-1, pt_pos to 1
	int cur=query(0,n-2);
	mi_val[n-1]=cur;
	is_sure[n-1]=1;
	while(mi_pos-pt_pos){
		if(mi_pos>pt_pos){ //mi on the right
			cur=query(pt_pos+1,mi_pos);
			if(cur<lst_mi){
				mi_val[pt_pos]=cur;
				is_sure[pt_pos]=1;
			}
			else{
				mi_val[pt_pos]=lst_mi;
			}
			if(cur<mi_val[mi_pos]){
				lst_mi=mi_val[mi_pos];
				swap(pt_pos,mi_pos);
				pt_pos--;
			}
			else if(cur<lst_mi){
				lst_mi=cur;
				pt_pos++;
			}
			else{
				pt_pos++;
			}
		}
		else{ //mi the left
			cur=query(mi_pos,pt_pos-1);
			if(cur<lst_mi){
				mi_val[pt_pos]=cur;
				is_sure[pt_pos]=1;
			}
			else{
				mi_val[pt_pos]=lst_mi;
			}
			if(cur<mi_val[mi_pos]){
				lst_mi=mi_val[mi_pos];
				swap(pt_pos,mi_pos);
				pt_pos++;
			}
			else if(cur<lst_mi){
				lst_mi=cur;
				pt_pos--;
			}
			else{
				pt_pos--;
			}
		}
	}
	vector<int> avl;
	vector<pair<int,int>> tdl;
//	for(int i=0;i<n;i++) cout<<is_sure[i]<<' '<<mi_val[i]<<endl;
	for(int i=0;i<n;i++){
		if(is_sure[i]) vis[mi_val[i]]=1;
	}
	for(int i=0;i<n;i++){
		if(!vis[i]) avl.push_back(i);
	}
	for(int i=0;i<n;i++){
		if(!is_sure[i]) tdl.emplace_back(mi_val[i],i);
	}
	for(int i=0;i<n;i++){
		if(is_sure[i]) ans[i]=mi_val[i];
	}
	sort(avl.begin(),avl.end());
	sort(tdl.begin(),tdl.end());
	assert(avl.size()==tdl.size());
	for(int i=0;i<avl.size();i++){
		ans[tdl[i].second]=avl[i];
	}
//	for(auto& at:ans) cout<<at<<' ';
//	cout<<'\n';
	return ans;
}

/*
0 1
6
4 2 3 5 0 1
*/

/*
0 1
10
4 5 2 1 8 7 3 0 9 6 
*/

/*

*/
