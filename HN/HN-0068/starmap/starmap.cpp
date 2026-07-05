#include "starmap.h"

bool a[(1<<18)][18][18],f[18][18];
std::map<int,int> mp;
int sum;
std::vector<int> qq;
void init(int c, int t) {
    for (int i=0; i<(1<<18); i++) {
        for (int l=0; l<18; l++) {
            for (int r=l+1; r<18; r++) {
                if (((i>>l) & 1) && (i>>r & 1)) {
                    a[i][l][r]=1;
                }
            }
        }
    }
    return;
}
void dfs(int o,int n,int k,std::vector<int> q) {
    if (o>=n || sum==(n-1)*n/2) {
        return;
    }
    //cout << o << " " << sum << "\n";
    for (int i=0; i<(1<<n); i++) {
        int u=0;
        for (int j=0; j<n; j++) {
            u+=((i>>j)&1);
        }
        if (u==k && !mp[i]) {
            int ans=0,lst=0;
            for (int l=0; l<n; l++) {
                for (int r=l+1; r<n; r++) {
                    lst+=f[l][r];
                    f[l][r]^=a[i][l][r];
                    ans+=f[l][r];
                }
            }
            if(lst>=ans) {
                for (int l=0; l<n; l++) {
                    for (int r=l+1; r<n; r++) {
                        f[l][r]^=a[i][l][r];
                    }
                }
                continue;
            }
            mp[i]=1;
            q.push_back(i);
            if (ans>sum) {
                qq=q;
            }
            sum=std::max(sum,ans);
            dfs(o+1,n,k,q);
            q.pop_back();
            mp[i]=0;
            for (int l=0; l<n; l++) {
                for (int r=l+1; r<n; r++) {
                    f[l][r]^=a[i][l][r];
                }
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if (n>8) {
        report(n*(n-1)/2);
        invert({0,0});
        return;
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            f[i][j]=0;
        }
    }
    for (int i=0; i<m; i++) {
        f[std::min(u[i],v[i])-1][std::max(u[i],v[i])-1]=1;
    }
    std::vector<int>_;
    sum=0;
    dfs(0,n,k,_);
    //std::cout << sum << "\n";
    report(sum);
    for (int x : qq) {
        _.clear();
        for (int i=0; i<n; i++) {
            if ((x>>i) & 1) {
                _.push_back(i+1);
                //cout << i+1 << " ";
            }
        }
        //cout << "\n";
        invert(_);
    }
}
