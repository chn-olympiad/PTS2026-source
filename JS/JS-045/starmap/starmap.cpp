#include<bits/stdc++.h>
#include "starmap.h"
#define x first
#define y second
#define pii pair<int,int>
using namespace std;
const int N = 500 + 5;
int mp[N][N];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    /*
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
    */
    vector<int>deg(n,0);
    set<pii>st,tt;
    memset(mp,0,sizeof mp);
    int ans = 0;
    for(int i=0;i<m;++i){
        u[i]--,v[i]--;
        mp[u[i]][v[i]] = 1;
        ans++;
        deg[u[i]]++;
        deg[v[i]]++;
    }
    for(int i=0;i<n;++i) st.insert({deg[i],i});
    vector<vector<int>>res;
    int cnt = 0;
    bool ok = 1;
    vector<int>vec;
    for(int i=0;i<p && cnt<p*5;++i){
        ++cnt;
        if(ok){
            for(int j=0;j<k;++j){
                vec.push_back(st.begin()->y);
                st.erase(*st.begin());
            }
        }
        sort(vec.begin(),vec.end());
        int tot = 0;
        for(int j=0;j<k;++j){
            for(int t=j+1;t<k;++t) tot += mp[vec[j]][vec[t]];
        }
        if(tot*2>=k*(k-1)/2){
            ok = 0;
            auto c = vec.back(); vec.pop_back();
            vec.push_back(st.begin()->y);
            if(!st.size()) break;
            st.erase(st.begin());
            //st.insert({deg[c],c});
            tt.insert({deg[c],c});
            --i; continue;
        }
        for(int j=0;j<k;++j) vec[j]++;
        res.push_back(vec);
        for(int j=0;j<k;++j) vec[j]--;
        for(int j=0;j<k;++j){
            for(int t=j+1;t<k;++t){
                int &x = mp[vec[j]][vec[t]];
                ans -= x;
                deg[vec[j]] -= x;
                deg[vec[t]] -= x;
                x ^= 1;
                ans += x;
                deg[vec[j]] += x;
                deg[vec[t]] += x;
            }
        }
        ok = 1;
        for(int j=0;j<k;++j){
            st.insert({deg[vec[j]],vec[j]});
        }
        for(auto c:tt) st.insert(c);
        vec.clear();
    }
    report(ans);
    for(auto c:res) invert(c);
}
