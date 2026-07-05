#include "perm.h"
//#include <cstdio>
int a[30009];
//using namespace std;

void init(int c, int t) {
    return;
}
bool b[30009];
std::vector<int> ans; 
std::vector<int> perm(int n){
	int q=n,wz0=-1;
	ans.clear();
	for(int i=0;i<n;i++)a[i]=0,b[i]=0;
	for(int i=0;i<n-1;i++){
		int u=query(i+1,n-1);
		if(u<q){
			a[i]=u;
			q=u;
		}
		if(u==0){
			wz0=i;
			break;
		}
	}
	if(wz0==-1)wz0=n-1;
	q=n;
	for(int i=n-1;i>wz0;i--){
		int u=query(0,i-1);
		//printf("& %d\n",u);
		if(u<q){
			a[i]=u;
			q=u;
		}
	}
	for(int i=0;i<n;i++){
		b[a[i]]=1;
	}
	for(int i=1;i<wz0;i++){
		if(!a[i]){
			int q=a[i-1]+1;
			while(b[q])q++;
			a[i]=q;
		}
		b[a[i]]=1;
	}
	for(int i=n-1-1;i>wz0;i--){
		if(!a[i]){
			int q=a[i+1]+1;
			while(b[q])q++;
			a[i]=q;
		}
		b[a[i]]=1;
	}
	for(int i=0;i<n;i++){
		//printf("%d ",a[i]);
		ans.push_back(a[i]);
	}
	return ans;
}
/*
0 1
6
4 2 3 5 0 1
*/
//grader
/*
#include <bits/stdc++.h>
#include "perm.h"

namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
    int c, t, m = 0;
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        //cerr<<"before:"<<clock()<<"\n";
        auto q = perm(n);
        //cerr<<"after:"<<clock()<<"\n";
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
//*///10 10 30 13 2 10 25 1 28 26 22 30 16 19 29 15 14 24 17 27 4 21 18 9 20 23 11 3 8 7 12 6 5

