#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	int x=-2,y=-1,i=0;
	vector<int>vc(n);
	int a[n];
	int b[2];
	for(int i=0;i<n;i++) a[i]=0;
	while(1){
		x=y;
		y=query(i+1,n-1);
		a[y]=1;
		if(x!=y)vc[i]=y;
		else break;
		i++;
	}
	b[0]=i;
	x=-2,y=-1,i=n-1;
	while(1){
		x=y;
		y=query(0,i-1);
		a[y]=1;
		if(x!=y) vc[i]=y;
		else break;
		i--;
	}
	b[1]=i;
	int z=0;
	if(vc[b[0]-1]>vc[b[1]+1]) z=1;
	for(int j=n-1;j>=0;j--){
		if(a[j]==0){
			vc[b[z]]=j;
			b[z]+=1-(z<<1);
			z=1-z;
		}
	}
	return vc;
}
//----------------------------------------------------
//I'm not able to use grader because I really don't know how to use "g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static".
//But I can ctrl+C "grader" to my code , although my **LIEQI** code got WA.
//I Day1+Day2 can't beyond __FL__ Day1 last year.__FL__ tql.
//I will take a rest and then ++ T3(Ox==Oy==0).I think I will get 8pts(5~6).
//And this one I think I can get 8(11,12)~20pts(1,2,3,11,12)./kel
//So SX I will get [8,18] + [16,28] = [24,46].
//O sh*t I can't understand T3 now.[16,28]->[8,20]./ll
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
//signed main() {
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
//
//114(
