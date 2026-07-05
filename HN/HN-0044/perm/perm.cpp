#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
    return ;
}

vector<int> perm(int n) {
    map<int, bool> vis;
    vector<int> ans, rem, mark;
    vector<pair<int, int> > vec;

    int mex = n;

    for(int i = 0 ; i < n ; ++ i)
        ans.push_back(-1), mark.push_back(-1);

    for(int i = 0 ; i < n - 1 ; ++ i) {
        int x = query(i + 1, n - 1);
        if(mex != x) {
            mex = x;
            ans[i] = x;
            vis[x] = true;

            if(x == 0) break ;
        }
        else mark[i] = max(mark[i], mex);
    }

    for(int i = n - 1 ; i ; -- i) {
        if(ans[i] == 0) break ;

        int x = query(0, i - 1);

        if(mex != x) {
            mex = x;
            ans[i] = x;
            vis[x] = true;
        }
        else mark[i] = max(mark[i], mex);
    }
    
    for(int i = 0 ; i < n ; ++ i) {
        if(ans[i] == -1) vec.push_back({mark[i], i});
        if(! vis[i]) rem.push_back(i);
    }

    sort(vec.begin(), vec.end());

    for(int i = 0 ; i < (int)vec.size() ; ++ i)
        ans[vec[i].second] = rem[i];
    
    return ans;
}