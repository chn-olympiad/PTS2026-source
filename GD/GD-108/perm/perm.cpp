#include "perm.h"




#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
map<int,int> mp[N];
vector<int> ans;
int nn;
set<int> s;
void init(int c, int t) {
    return;
}
int qry(int L,int R){
    if(L==0&&R==nn-1){
        mp[L][R]=nn;
        return nn;
    }
	if(mp[L].find(R)!=mp[L].end()){
		return mp[L][R];
	}
	int res=query(L,R);
	mp[L][R]=res;
	return res;
}
std::vector<int> perm(int n) {
    nn=n;
	for(int i=0; i<n; i++){
		mp[i].clear();
	}
	ans.clear();
	ans.shrink_to_fit();
	s.clear();
	for(int i=0; i<n; i++){
		s.insert(i);
	}
	for(int i=0; i<n; i++){
		ans.push_back(-1);
	}
    int l=0,r=0;
    for(int i=n-1; i>=0; i--){
        if(qry(0,i)==0){
            l=i+1;
            r=i+1;
            break;
        }
    }
	ans[l]=0;
	s.erase(l);
	int Ql=qry(0,r),Qr=qry(l,n-1);
	for(int i=1; i<n; i++){
		if(Ql>i&&Qr>i){
			auto it=s.lower_bound(l);
			int j=(*it);
			ans[j]=i;
			s.erase(j);
			continue;
		}
		if(Ql>i){
			while(1){
				l--;
				Qr=qry(l,n-1);
				if(Qr>i){
					ans[l]=i;
					s.erase(l);
					break;
				}
			}
		}else{
			while(1){
				r++;
				Ql=qry(0,r);
				if(Ql>i){
					ans[r]=i;
					s.erase(r);
					break;
				}
			}
		}
	}
    return ans;
}
