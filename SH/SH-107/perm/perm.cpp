#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=19;
int p[N],num[N][N];
bool st[N];
int get(int n){
	for(int i=0;i<n;i++)
		if(!st[i]) return i;
	return n;
}
bool OK(int n){
	for(int l=1;l<=n;l++){
		for(int i=0;i<n;i++) st[i]=0;
		for(int r=l;r<=n;r++){
			st[p[r]]=1;
			if(get(n)!=num[l][r]) return 0;
		}
	}
	return 1;
} 
std::vector<int> perm(int n) {
	for(int l=1;l<=n;l++)
		for(int r=l;r<=n;r++)
			num[l][r]=query(l-1,r-1);
	for(int i=1;i<=n;i++) p[i]=i-1;
	vector<int> ans;
	do{
		if(OK(n)){
			for(int i=1;i<=n;i++) ans.push_back(p[i]);
			return ans;
		}
	}while(next_permutation(p+1,p+1+n));
	return ans;
}
