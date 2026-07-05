#include <bits/stdc++.h>
//#include "perm.h"
using namespace std;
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


const int maxn=3e4+10;
int sid,a[maxn],L,R,vis[maxn],st[maxn],tp,val,op[maxn];
vector<int>ans;
int query(int l,int r);
void init(int c,int t){
	sid=c;
	return;
}
std::vector<int>perm(int n){
	for(int i=0;i<n;i++){
		vis[i]=0;
		op[i]=0;
	}
	if(sid==9||sid==10){
		vis[0]=1;
		a[0]=0;
		L=R=0;
	}
	else{
		int l=0,r=n-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(l,mid)){
				r=mid-1;
			}
			else{
				l=mid+1;
			}
		}
		a[l]=0;
		vis[0]=1;
		L=R=l;
	}
	for(int i=1;i<n;i++){
		if(vis[i]){
			continue;
		}
		if(L==0&&!op[i]){
			for(int j=i;j<n;j++){
				op[j]=2;
			}
		}
		if(R==n-1&&!op[i]){
			for(int j=i;j<n;j++){
				op[j]=1;
			}
		}
		if(!op[i]){
			val=query(0,R);
			for(int j=i;j<val;j++){
				op[j]=1;
			}
			op[val]=2;
		}
		if(op[i]==1){
			while(L>0){
				L--;
				st[++tp]=L;
				val=query(L,R);
				if(val>i){
					for(int j=i;j<val;j++){
						a[st[tp]]=j;
						vis[j]=1;
						tp--;
					}
					break;
				}
			}
		}
		else{
			while(R<n){
				R++;
				st[++tp]=R;
				val=query(L,R);
				if(val>i){
					for(int j=i;j<val;j++){
						a[st[tp]]=j;
						vis[j]=1;
						tp--;
					}
					break;
				}
			}
		}
	}
	vector<int>().swap(ans);
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}


signed main() {
	freopen("perm2.in","r",stdin);
    int c, t, m = 0;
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
        auto q = perm(n);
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
