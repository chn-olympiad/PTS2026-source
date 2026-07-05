#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=15,M=3e4+10;
void init(int c,int t) {
    return;
}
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
vector<int> q;
int mp[N][N];
int vis[N];
int hav[N];
bool check(int n){
	
	for(int l=0;l<n;l++){
		for(int i=0;i<=n;i++) hav[i]=0;
		int cnt=0;
		for(int r=l;r<n;r++){
			hav[q[r]]=1;
			while(hav[cnt]) cnt++;
			if(cnt!=mp[l][r]) return 0;
		}
	}	
	return 1;
}
bool dfs(int now,int n){
	if(now==n){
		return check(n);
	}
	if(q[now]==0||q[now]==1){
		return dfs(now+1,n);
	}
	for(int i=0;i<n;i++){
		if(vis[i]==0){
			q[now]=i;
			vis[i]=1;
			if(dfs(now+1,n)) return 1;
			vis[i]=0;
		}
	}
	return 0;
}
int h[M];
int g[M];
std::vector<int> perm(int n) {
    for(int i=0;i<=n;i++){
    	vis[i]=hav[i]=0;
	}q.clear();
    for(int i=0;i<n;i++) q.push_back(-1);
    if(n<=10){//1-3
    	for(int i=0;i<n;i++){
    		for(int j=i;j<n;j++){
    			mp[i][j]=query(i,j);
			}
		}
		int tp;
		for(int i=0;i<n;i++){
			if(mp[i][i]!=0){
				q[i]=0;
				tp=i;
			}
		}
		for(int i=tp;i>=0;i--){
			if(mp[i][tp]!=1){
				q[i]=1;
				break;
			}
		}
		for(int i=tp;i<n;i++){
			if(mp[tp][i]!=1){
				q[i]=1;
				break;
			}
		}
		
		vis[0]=vis[1]=1;
		dfs(0,n);
	}
	else{//A
		q[0]=0;g[0]=1;
		for(int i=0;i<n;i++) h[i]=query(0,i);
		for(int i=1;i<n;i++){
			if(h[i]!=h[i-1]){
				q[i]=h[i-1];
				g[q[i]]=1;
			}
		}
		int cnt=0;
		for(int i=0;i<n;i++){
			if(q[i]!=-1) continue;
			while(g[cnt]) cnt++;
			q[i]=cnt++;
		}
	}
    return q;
}
//int main(){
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
//}
