//#include <bits/stdc++.h>
#include "perm.h"
//int query(int l,int r);

int Task; 
void init(int c,int t){
	Task=c;
    return;
}
std::map<std::pair<int,int>,int>mp;
int Query(int x,int y){
	if(mp.count(std::make_pair(x,y))) return mp[std::make_pair(x,y)];
	return query(x,y);
}
std::vector<int>perm(int n){
	mp.clear();
    std::vector<int>ans(n);
    std::vector<std::pair<int,int>>now;
    int pos0=-1,l=0,r=n-1;
    if(Task>=9&&Task<=10) pos0=0;
	else{
		while(l<=r){
	    	int mid=(l+r)>>1;
	    	if(Query(0,mid)>0) pos0=mid,r=mid-1;
	    	else l=mid+1; 
		}
	}
	ans[pos0]=0;
	l=r=pos0;
	now.push_back(std::make_pair(-1,-1));
	for(int i=1;i<n;i++){
		if(Query(l,r)!=i){
			now.push_back(std::make_pair(l,r));
			continue;
		}
		else now.push_back(std::make_pair(-1,-1));
		if(Query(0,r)==i){
			int L=r+1,R=n-1,pos=n;
			while(L<=R){
				int mid=(L+R)>>1;
				if(Query(l,mid)!=i) pos=mid,R=mid-1;
				else L=mid+1;
			}
			ans[pos]=i;
			r=pos;
		}
		else{
			int L=0,R=l-1,pos=-1;
			while(L<=R){
				int mid=(L+R)>>1;
				if(Query(mid,r)!=i) pos=mid,L=mid+1;
				else R=mid-1;
			}
			ans[pos]=i;
			l=pos;
		}
	}
	for(int i=0;i<n;i++){
		if(now[i].first==-1) continue;
		for(int j=now[i].first;j<=now[i].second;j++){
			if(ans[j]||j==pos0) continue;
			ans[j]=i;
			break;
		}
	}
    return ans;
}

//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
//        if (l < 0 or r > n - 1 or l > r) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
//int query (int l, int r) {
//    return grader::query(l, r);
//}
//
//signed main() {
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
//    int c, t, m = 0;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n;
//        std::cin >> n;
//        std::vector<int> p(n);
//        for (int j = 0; j < n; j++) std::cin >> p[j];
//        grader::n = n;
//        grader::m = 0;
//        grader::p = p;
//        auto q = perm(n);
//        if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            return 0;
//        }
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
//        m = std::max(m, grader::m);
//    }
//    std::cout << "Correct.\n" << m << std::endl;
//    return 0;
//}
