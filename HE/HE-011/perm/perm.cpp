#include <bits/stdc++.h>
using namespace std;
#include "perm.h"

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

const int N=3e4+10;

void init(int c,int t) { return ; }

int Query(int l,int r) { return query(l-1,r-1) ; }

int m;
int vis[N],t[N];

int lowbit(int x) { return x & -x ; }

void U(int x){
	for(int i=x;i<=m;i+=lowbit(i)) t[i]++;
}

int Q(int x){
	int ans=0;
	for(int i=x;i;i-=lowbit(i)) ans+=t[i];
	return ans;
}

vector<int> perm(int n){
	m=n;
	for(int i=1;i<=n;i++) vis[i]=t[i]=0;
	int l=1,r=n;
	while(l<=r){
		int mid=(l+r)>>1;
		if(Query(1,mid)) r=mid-1;
		else l=mid+1; 
	}
	vector<int>Ans;
	Ans.resize(n);
	Ans[l-1]=0; U(l);
	int L=l,R=l;
	//cerr<<l<<endl;
	//cerr<<"OK\n";
	for(int i=1;i<n;i++){
		//if(i%1==0) cerr<<"I: "<<i<<endl;
		if(Query(L,R)>i){
			int l=L,r=R,num=Q(L-1);
			while(l<=r){
				int mid=(l+r)>>1;
				if(Q(mid)-num<mid-L+1) r=mid-1;
				else l=mid+1;
			}
			U(l); Ans[l-1]=i;
			continue;
		}
		if(Query(1,R)>i){
			int l=1,r=L-1;
			while(l<=r){
				int mid=(l+r)>>1;
				if(Query(mid,R)>i) l=mid+1;
				else r=mid-1;
			}
			U(r); Ans[r-1]=i; L=r;
			//cerr<<"P: "<<r<<endl;
			continue;
		}
		int l=R+1,r=n;
		while(l<=r){
			int mid=(l+r)>>1;
			if(Query(L,mid)>i) r=mid-1;
			else l=mid+1;
		}
		U(l); Ans[l-1]=i; R=l;
		//cerr<<"P: "<<l<<endl;
		continue;
	}
	//cerr<<"OK\n";
	//for(int i=0;i<n;i++) cerr<<Ans[i]<<" ";
	//cerr<<endl;
	return Ans;
}
//
//signed main() {
//	freopen("in.in","r",stdin);
//	freopen("1.out","w",stdout);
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
