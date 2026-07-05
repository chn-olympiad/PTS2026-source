#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	return;
}
int a[31][31];
bool f[31];
bool check(vector<int> s,int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			f[s[j]]=1;
			for(int x=0;x<a[i][j];x++)if(!f[x])return false;
			if(f[a[i][j]])return false;
		}	
		f[s[i]]=0;

	}
	return true;
}
vector<int> perm(int n){
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			 a[i][j]=query(i,j);
		}
	}
	vector<int> s;
	s.clear();
	for(int i=0;i<n;i++)s.push_back(i);
	do{
		if(check(s,n))return s;
	}while(next_permutation(s.begin(),s.end()));
}
