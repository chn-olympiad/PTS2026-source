#include "perm.h"
#include<bits/stdc++.h>
#define N 30005
using namespace std;
int c,t,mini[N],maxi[N],gt[N];
int q[105][105];
vector<int> r;
void init(int c, int t) {
    ::c=c,::t=t;
    return;
}
set<int> s;
namespace G {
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
std::vector<int> perm(int n) {
    if(c>=9&&c<=10){
    r.clear(); r.resize(n,-1);
    memset(mini,0x3f,sizeof(mini));
    memset(maxi,-1,sizeof(maxi));
    memset(gt,0,sizeof(gt));
    for(int i=0;i<n;i++) mini[i]=n;
    int ls=1;
    r[0]=0;
    for(int i=1;i<n;i++){
        int res=query(0,i); gt[i]=res;
        if(res==i+1){
            int j=i-1;
            // while(gt[j]==gt[i-1]&&j>0) mini[j]=min(mini[j],res-1),j--;
        }
        if(res!=ls){
            r[i]=ls;
        }
        else maxi[i]=max(maxi[i],res+1);
        ls=res;
    }
    s.clear();
    for(int i=0;i<n;i++) s.insert(i);
    for(int i=0;i<n;i++){
        // if(r[i]==-1) cout<<"("<<maxi[i]<<","<<mini[i]<<") ";
        if(r[i]!=-1) s.erase(s.find(r[i]));
    }
    // // for(auto x:s) cout<<x<<" "; cout<<"\n";
    for(int i=0;i<n;i++) if(r[i]==-1) r[i]=*s.lower_bound(maxi[i]),s.erase(s.find(r[i]));
    return r;}
    r.clear();
    memset(q,0,sizeof(q));
    for(int i=0;i<n;i++) r.push_back(i);
    for(int i=0;i<n;i++) for(int j=i;j<n;j++) q[i][j]=query(i,j);
    do{
        G::n=n;
        // for(auto x:r) cout<<x<<" "; cout<<"\n";
        for (int l = 0; l < n; l++){
            set<int> s;
            for(int i=0;i<=n;i++) s.insert(i);
            for (int R = l; R < n; R++) {
                if(s.find(r[R])!=s.end()) s.erase(s.find(r[R]));
                // cout<<l<<" "<<R<<" "<<*s.begin()<<" "<<q[l][R]<<"\n";
                if(*s.begin()!=q[l][R]) goto fail;
            }
        }
        return r;
        fail:;
    }while(next_permutation(r.begin(),r.end()));
    // for (int l = 0; l < n; l++){
    //     for (int r = l + 1; r < n; r++) {
    //         int resp = G::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    //         int resq = G::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
    //         if (resp != resq) {
                
    //         }
    //     }
    // }
    return r;
}
