#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C,T,n,vis[30005],b[120][120];
vector<int> a(9952);
vector<int> ans(30005,0);
void init(int c, int t) {
    C=c,T=t;
    return;
}
int Ask(std::vector<int> w) {
        std::vector<int> s(n,0);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
void dfs(int pos){
    if(pos>=n){
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = Ask(std::vector<int>(a.begin() + l, a.begin() + r + 1));
                if (resp != b[l][r]) {
        // for(int i=0;i<n;++i){
        //     cout<<a[i]<<' ';
        // }
    //     cout<<endl;
    // cout<<l<<' '<<r<<' '<<b[l][r]<<' '<<resp<<endl;
                    return;
                }
            }
        ans=std::vector<int>(a.begin(), a.begin() + n);
        return;
    }
    for(int i=0;i<n;++i){
        if(vis[i])continue;
        a[pos]=i;
        vis[i]=1;
        dfs(pos+1);
        vis[i]=0;
    }
}
vector<int> perm(int N) {
    n=N;
    if(C == 11 || C == 12) {
        for(int i = 0; i < n - 1; ++i) {
            // cout << i + 1 << ' ' << n - 1;
            ans[i] = query(i + 1, n - 1);
            if(ans[i] == 0){
                for(int j = n - 1; j > i; --j) {
                    // cout << 0 << ' ' << i - 1;
                    ans[j] = query(0, j - 1);
                    if(ans[j] == 0){
                        break;
                    }
                }
                break;
            }
        }
    }else if(C == 9 || C == 10) {
        ans[0]=0;
        vector<int>a(n);
        a[0]=0;
        for(int i = 1; i < n; ++i) {
            a[i] = query(0, i);
            // cout<<a[i]<<' ';
        }
        for(int i = 1, num = 0, pos = 1, maxn = n - 1; i < n; ++i) {
            if(a[i] != a[i - 1]) {
                ans[i] = a[i - 1];
                num = a[i] - 1;
                while(pos < i) {
                    if(!ans[pos]){
                        if(num > a[i - 1])
                            ans[pos] = num--;
                        else
                            ans[pos] = maxn--;
                    }
                    pos++;
                }
            }
        }
        // cout<<endl;
        // for(int i=0;i<n;++i){
        //     cout<<ans[i]<<' ';
        // }
    }else if(1<=C&&C<=3){
        for(int i=0;i<n;++i){
            for(int j=i;j<n;++j){
                // cout<<i<<' '<<j<<'\n';
                b[i][j]=query(i,j);
            }
        }
        dfs(0);
        // cout<<endl;
        // for(int i=0;i<n;++i){
        //     cout<<ans[i]<<' ';
        // }
    }else{
        for(int i=0;i<n;++i){
            ans[i]=i;
        }
    }
    return std::vector<int>(ans.begin(), ans.begin() + n);
}
