#include "perm.h"
#include<iostream>
#include<algorithm>
#include<map>
#include<set>

using namespace std;

namespace{
int _id,T;
int a[30005];
bool vis[30005];
map<pair<int,int>,int>mem;
static inline int ask(int l,int r){
    if(mem.count({l,r}))
        return mem[{l,r}];
    return mem[{l,r}]=query(l,r);
}
}

void init(int c, int t) {
    _id=c;
    T=t;
    return;
}
vector<int> perm(int n) {
    vector<int>ret;
    if(9<=_id&&_id<=10){
        for(int i=1;i+1<n;++i)
            a[i]=query(0,i);
        for(int i=0;i<=n;++i)
            vis[i]=false;
        a[0]=1;
        a[n-1]=n;
        ret.resize(n,-1);
        ret[0]=0;
        for(int i=1;i<n;++i){
            if(a[i]>a[i-1]){
                ret[i]=a[i-1];
                vis[a[i-1]]=true;
            }
        }
        for(int i=0,j=1;i<n;++i){
            if(ret[i]==-1){
                while(vis[j])
                    ++j;
                ret[i]=j++;
            }
        }
        // for(auto x:ret)
        //     cerr<<x<<' ';
        // cerr<<endl;
        // for(int i=0;i<n;++i)
        //     cerr<<a[i]<<' ';
        // cerr<<endl;
    }else if(11<=_id&&_id<=12){
        for(int i=0;i+1<n;++i)
            a[i]=query(0,i);
        for(int i=0;i<=n;++i)
            vis[i]=false;
        int o=-1;
        for(int i=0;i<n;++i){
            if(a[i]>0){
                o=i;
                break;
            }
        }
        vector<int>ls,rs;
        for(int i=o;i+1<n;++i){
            rs.push_back(a[i]);
            vis[a[i]]=true;
        }
        for(int i=0;i<n;++i)
            if(!vis[i])
                ls.push_back(i);
        sort(ls.begin(),ls.end());
        sort(rs.begin(),rs.end());
        ret.insert(ret.end(),ls.rbegin(),ls.rend());
        ret.insert(ret.end(),rs.begin(),rs.end());
        // for(auto x:ls)
        //     cerr<<x<<' ';
        // cerr<<" | ";
        // for(auto x:rs)
        //     cerr<<x<<' ';
        // cerr<<endl;
        // for(int i=0;i<n;++i)
        //     cerr<<a[i]<<' ';
        // cerr<<endl;
        // for(auto x:ret)
        //     cerr<<x<<' ';
        // cerr<<endl;
    }else{
        mem.clear();
        for(int i=0;i<=n;++i)
            vis[i]=false;
        ret.resize(n,-1);
        int zero=n-1;
        {
            int l=0,r=n-2;
            while(l<=r){
                int mid=(l+r)>>1;
                if(ask(0,mid)>0){
                    zero=mid;
                    r=mid-1;
                }else
                    l=mid+1;
            }
        }
        int L=zero,R=zero;
        ret[zero]=0;
        set<int>st;
        for(int x=1;x<n;){
            // cerr<<"look for "<<x<<" ["<<L<<' '<<R<<"]"<<endl;
            if(ask(0,R)==x){
                int l=R+1,r=n-2,pos=n-1;
                while(l<=r){
                    int mid=(l+r)>>1;
                    if(ask(L,mid)>x){
                        pos=mid;
                        r=mid-1;
                    }else
                        l=mid+1;
                }
                ret[pos]=x;
                r=ask(L,pos)-1;
                for(int i=R+1;i<pos;++i)
                    st.insert(i);
                R=pos;
                for(int i=x+1;i<=r;++i){ // 这里要区分左右吗？
                    ret[*st.begin()]=i;
                    st.erase(st.begin());
                }
                x=ask(L,pos);
            }else{
                int l=1,r=L-1,pos=0;
                while(l<=r){
                    int mid=(l+r)>>1;
                    if(ask(mid,R)>x){
                        pos=mid;
                        l=mid+1;
                    }else
                        r=mid-1;
                }
                ret[pos]=x;
                r=ask(pos,R)-1;
                for(int i=pos+1;i<L;++i)
                    st.insert(i);
                L=pos;
                for(int i=x+1;i<=r;++i){
                    ret[*st.begin()]=i;
                    st.erase(st.begin());
                }
                x=ask(pos,R);
            }
        }
        // for(auto x:ret)
        //     cerr<<x<<' ';
        // cerr<<endl;
    }
    return ret;
}
/*
9 2
9
0 3 2 1 4 8 7 5 6
11
0 3 2 1 4 8 7 5 6 9 10
*/
/*
11 1
11
7 5 3 2 1 0 4 6 8 9 10
*/

/*
#include <bits/stdc++.h>
#include "perm.h"

namespace scoring{
double f(int x){
    if(x<=100)
        return 1;
    if(x<=200)
        return 1-sqrt(x-100)/50;
    if(x<=4950)
        return 0.8-sqrt(x-200)/170;
    return 0;
}
double g(int x){
    if(x<=30000)
        return 1;
    if(x<=30015)
        return 1-(7.*(x-30000))/(5.*(5*x-149991));
    if(x<=60000)
        return 0.75-sqrt(x-30015)/700;
    return 0.5-sqrt(x-60000)/2500;
}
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
            exit(1);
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
            std::cout << "Invalid operation. (|result| != n)" << std::endl;
            return 1;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 1;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++){
            std::vector<int> s1(n);
            std::vector<int> s2(n);
            int resp=0,resq=0;
            for (int r = l; r < n; r++) {
                ++s1[p[r]];
                ++s2[q[r]];
                while(resp<n&&s1[resp])
                    ++resp;
                while(resq<n&&s2[resq])
                    ++resq;
                if (resp != resq) {
                    std::cout << "Wrong answer. [" <<l<<' '<<r<<"]" << std::endl;
                    return 1;
                }
            }
        }
        // for (int l = 0; l < n; l++)
        //     for (int r = l + 1; r < n; r++) {
        //         int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
        //         int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
        //         if (resp != resq) {
        //             std::cout << "Wrong answer. [" <<l<<' '<<r<<"]" << std::endl;
        //             return 1;
        //         }
        //     }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct. " << std::setw(5) << m << "  ";
    if(c<=3)
        std::cout<<"\033[32;1mAccepted\033[0m"<<std::endl;
    else if(c<=8)
        std::cout<<"\033[32;1mScoring\033[0m "<<scoring::f(m)<<" (F "<<c<<")"<<std::endl;
    else
        std::cout<<"\033[32;1mScoring\033[0m "<<scoring::g(m)<<" (G "<<c<<")"<<std::endl;
    return 0;
}
*/

// TeamA$2026SX_Day2*AC~