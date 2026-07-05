#include<bits/stdc++.h>
#include"perm.h"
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
using namespace std;
void init(int c, int t) {return;}
std::vector<int>perm(int n){
	if(n==1)return std::vector<int>{0};
	std::vector<int>v(n),c(n);
	for(auto&it:v)it=-1;
	for(auto&it:c)it=-1;
	int now;
	int r=n-2;now=n;
	for(;~r;--r){
		int x=query(0,r);
		if(x!=now)now=x,v[r+1]=x,c[x]=r+1;
		if(x==0)break;
	}
	if(r==-1)v[0]=0,c[0]=0;
	int l=1;now=n;
	for(;v[l-1]!=0&&l<n;++l){
		int x=query(l,n-1);
		if(x!=now)now=x,v[l-1]=x,c[x]=l-1;
	}now=0;
	for(int l=c[0]-1,r=c[0]+1,fl=c[0],fr=c[0];;){
		while(l>=0&&v[l]==-1)--l;
		while(r<n&&v[r]==-1)++r;
		if(l<0&&r>=n)break;
		if((l>=0&&r<n&&v[l]<v[r])||(l>=0&&r>=n)){
			for(int i=l+1;i<=fl-1;++i){
				while(c[now]!=-1)++now;
				c[now]=1;v[i]=now;
			}fl=l;--l;
		}else{
			for(int i=fr+1;i<=r-1;++i){
				while(c[now]!=-1)++now;
				c[now]=1;v[i]=now;
			}fr=r;++r;
		}
	}
	return v;
}
//int main()
//{
//	int c, t, m = 0;
//    std::cin >>c >> t;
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
//	return 0;
//}
