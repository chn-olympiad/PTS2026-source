#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define MULTI_CASES
#define ll long long
// #define int ll
#define vi vector<int>
#define PII pair<int,int>
#define ull unsigned long long
const int MaxN=3e5+100;
const int INF=1e9;
const int mod=998244353;
int T=1,N,M,c;
// int a[MaxN];
bool c910=0;
void init(int c, int t) {
	if(c==9||c==10){
		c910=1;
	}
    return;
}
std::vector<int> perm(int n) {
	vi a(n);
	for(int i=0;i<n;i++){
		a[i]=-1;
	}
	int cnt=INF;
	int pos=0;
	map<int,int>mp;
	for(int i=n-2;i>=0;i--){
		int ct=query(0,i);
		if(ct!=cnt){
			cnt=ct;
			a[i+1]=ct;
			mp[ct]=1;
		}
		if(ct==0){
			pos=i;
			break;
		}
	}
	cnt=INF;
	for(int i=1;i<n;i++){
		if(pos+2==i)break;
		int ct=query(i,n-1);
		if(ct!=cnt){
			cnt=ct;
			a[i-1]=ct;
			mp[ct]=1;
		}
		if(ct==0)break;
	}
	vi b;
	for(int i=0;i<n;i++){
		if(!mp[i]){
			b.push_back(i);
		}
	}

	int des=a[0];
	int id=lower_bound(b.begin(),b.end(),des)-b.begin();
	int poss=0;
	map<int,int>mp2;
	for(int i=0;i<n;i++){
		if(a[i]==-1){
			// auto id=lower_bound(b.begin(),b.end(),des)-b.begin();
			while(mp2[poss])poss++;
			a[i]=b[poss];
			mp2[poss]=1;

			poss++;
			// b.erase(b.begin()+id);
		}
		else{
			des=a[i];
			id=lower_bound(b.begin(),b.end(),des)-b.begin();
			poss=id;
		}
		if(a[i]==0){
			break;
		}
	}
	des=a[n-1];
	id=lower_bound(b.begin(),b.end(),des)-b.begin();
	for(int i=n-1;i>=0;i--){
		if(a[i]==-1){
			// auto id=lower_bound(b.begin(),b.end(),des)-b.begin();
			while(mp2[poss])poss++;
			a[i]=b[poss];
			mp2[poss]=1;

			poss++;
			// b.erase(b.begin()+id);
		}
		else{
			des=a[i];
			id=lower_bound(b.begin(),b.end(),des)-b.begin();
			poss=id;
		}
		if(a[i]==0){
			break;
		}
	}
	return a;
    // query(0, 3);
    // query(3, 4);
    // query(1, 5);
    // query(3, 5);
    // return std::vector<int>{4, 2, 5, 3, 0, 1};
}
