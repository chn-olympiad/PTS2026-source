#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int tid;
namespace sol1{
    const int N = 13;
    int mex[N][N], b[N], top;
    vector<int> p;
    vector<int> perm(int n){
        for (int i=0;i<n;++i)
            for (int j=i;j<n;++j)
                mex[i][j] = query(i, j);
        p.resize(n);
        for (int i=0;i<n;++i) p[i] = i;
        do {
            bool flag = 1;
            for (int i=0;i<n;++i){
                for (int j=0;j<=n;++j) b[j] = 0;
                top = 0;
                for (int j=i;j<n;++j){
                    ++b[p[j]];
                    while (b[top]) ++top;
                    if (mex[i][j]!=top){
                        flag = 0;
                        break;
                    }
                }
                if (!flag) break;
            }
            if (flag) return p;
        }
        while (next_permutation(p.begin(), p.end()));
    }
}
namespace sol2{
    const int N = 3e4+4;
    int mex[N], s[N], l, r;
    vector<int> p;
    vector<int> perm(int n){
        p.resize(n);
        p[0] = 0;
        mex[0] = 1;
        l = r = 0;
        for (int i=1;i<n;++i){
            mex[i] = query(0, i);
            if (mex[i]>mex[i-1]){
                p[i] = mex[i-1];
                for (int j=mex[i-1]+1;j<mex[i];++j)
                    p[s[++l]] = j;
            }
            else {
                s[++r] = i;
            }
        }
        return p;
    }
}
namespace sol3{
    vector<int> p;
    vector<int> perm(int n){
        int l = 0, r = n, mid;
        while (l<r){
            mid = l+r>>1;
            if (query(0, mid)==0) l = mid + 1;
            else r = mid;
        }
        p.resize(n);
        mid = l, r = l;
        p[l] = 0;
        int now = 0;
        while (l!=0&&r!=n-1){
            int tmp = query(l, r+1);
            if (tmp==now+2) p[++r] = ++now;
            else p[--l] = ++now;
        }
        if (l!=0){
            for (int i=l-1;i>=0;--i) p[i] = now+l-i;
        }
        else if (r!=n-1){
            for (int i=r+1;i<n;++i) p[i] = now+i-r;
        }
        return p;
    }
}
void init(int c, int t) {tid = c;}
vector<int> perm(int n) {
    if (tid<=3) return sol1::perm(n);
    else if (9<=tid&&tid<=10) return sol2::perm(n);
    else if (11<=tid&&tid<=12) return sol3::perm(n);
	return vector<int>(n);
}