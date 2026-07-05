#include<bits/stdc++.h>
#include "perm.h"
//#define int long long
//#define endl '\n'
#define si signed 
#define ui unsigned
#define ull ui long long
#define lll __int128
#define rep(i,x,y) for(int i=x;i<=y;++i)
#define per(i,x,y) for(int i=x;i>=y;--i)
#define at(x,y) for(auto x:y)
#define fst ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fp(s) string sssss=s;freopen((sssss+".in").c_str(),"r",stdin);freopen((sssss+".out").c_str(),"w",stdout);
#define eush emplace
#define pb push_back
#define pf push_front
#define pob pop_back
#define pof pop_front
#define eb emplace_back
#define inl inline
using namespace std;
//
//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (auto x: w) s[x] = 1;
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
////	cout<<l<<' '<<r<<' '<<grader::query(l,r)<<endl;
//    return grader::query(l, r);
//}

//my code start
const int N=3e4+5;
bool vis[N];
vector<int>g[N];
void init(int c,int t){
	
}
vector<int> perm(int n){
	int idx=0,now=n;
	vector<int>ans;
	queue<int>q;
	rep(i,1,n) ans.pb(0); 
	rep(i,0,n+1) vis[i]=0;
	rep(i,0,n+1) g[i].clear();
	rep(i,2,n){
		int x=query(i-1,n-1);
		if(now!=x){
			ans[i-2]=x;
			vis[x]=1;
			if(!x){
				idx=i-1;
				break;
			}
		}else g[x+1].pb(i-1);
		now=x;
	}
	now=n;
	per(i,n-1,idx){
		int x=query(0,i-1);
		if(now!=x){
			ans[i]=x;
			vis[x]=1;
		}else g[x+1].pb(i+1);
		now=x;
	}
	rep(i,0,n-1){
		at(j,g[i]) q.push(j);
		if(!vis[i]){
			ans[q.front()-1]=i;
			q.pop();
		}
	}
//	at(x,ans) cout<<x<<' ';
//	cout<<endl;
	return ans;
}
//my code end
//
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
////                	cout<<l<<' '<<r<<endl;
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
//        m = std::max(m, grader::m);
//    }
//    std::cout << "Correct.\n" << m << std::endl;
//    return 0;
//}
