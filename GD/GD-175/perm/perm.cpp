#include "perm.h"
#include<bits/stdc++.h>
using namespace std; 
const int N=3e5+10;
int C;
void init(int c, int t) {
	C=c;
	return;
}
//int nn, m;
//vector<int> p;
//int ask(std::vector<int> w) {
//    std::vector<int> s(nn+10);
//    for (int x: w) s[x] = 1;
//    for (int i = 0; i < nn; i++)
//        if (!s[i])
//            return i;
//    return nn;
//}
//    int query(int l, int r) {
//        if (l < 0 or r > nn - 1 or l > r) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
std::vector<int> perm(int n) {
	if(C>=9&&C<=10){
		int r=0;
		vector<int>ans(n);
		stack<int>ept;
		int val;
		for(int i=1;i<n;){
			do{
				r++;
				ept.push(r);
				val=query(0,r);
			}while(val<=i);
			while(val>i){
				ans[ept.top()]=i++;
				ept.pop();
			}
		}
		return ans;	
	}
	int l=0,r=n-1;
	vector<int>ans(n);
	while(l<r){
		int mid=(l+r)/2;
	//	cout<<l<<" "<<mid<<"\n";
		if(query(l,mid)>0)r=mid;
		else l=mid+1;
	}
	ans[l]=0,r=l;
	if(C>=11&&C<=12){
		set<int>s;
		for(int i=1;i<n;i++)s.insert(i);
		if(l<n/2){
			for(int i=0;i<l;i++){
				int num=query(i+1,n-1);
				ans[i]=num;
				s.erase(num);
			}
			for(int i=l+1;i<n;i++)ans[i]=*s.begin(),s.erase(s.begin());
		}
		else{
			for(int i=l+1;i<n;i++){
				int num=query(0,i-1);
				ans[i]=num;
				s.erase(num);
			}
			for(int i=l-1;i>=0;i--)ans[i]=*s.begin(),s.erase(s.begin());	
		}
		return ans;
	}
	stack<int>ept;
	for(int i=1;i<n;){
		int val=query(0,r);
		if(val>i){
			do{
				l--;
				ept.push(l);
				val=query(l,r);
			}while(val<=i);
			while(val>i){
				ans[ept.top()]=i++;
				ept.pop();
			}
		}
		else{
			do{
				r++;
				ept.push(r);
				val=query(l,r);
			}while(val<=i);
			while(val>i){
				ans[ept.top()]=i++;
				ept.pop();
			}
		}
	}
	return ans;
}
//signed main() {
//    int c, t, m = 0;
//    freopen("perm3.in","r",stdin);
////	freopen("perm.out","w",stdout);
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        std::cin >> nn;
//        p.resize(nn);
//        for (int j = 0; j < nn; j++) std::cin >> p[j];
//        auto q = perm(nn);
//        for(auto e:q)cout<<e<<" ";
//        cout<<"\n";
//    }
//    return 0;
//}
