#include<bits/stdc++.h>
#include "perm.h"
#define LL long long
#define P pair<int,int>
#define fi first
#define se second
#define vec vector<int>
#define sz(x) ((int)(x).size())
#define fr(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);
using namespace std;
const int N=1e5+5;
int id,n,f[N];
void init(int c, int t){
    id=c;
    return;
}
inline int ask(int l,int r){
    if(l==0&&r==n-1) return n;
    return query(l,r);
}
namespace solA{
    inline vec sol(){
        vec p(n,-1);p[0]=0;f[0]=1;
        for(int i=1;i<n;i++) f[i]=ask(0,i);
        set<int>em;
        for(int i=1;i<n;i++) em.insert(i);
        for(int i=1;i<n;i++) if(f[i]^f[i-1]){
            p[i]=f[i-1];em.erase(i);
            for(int j=f[i-1]+1;j<f[i];j++){
                int x=*em.begin();em.erase(x);
                p[x]=j;
            }
        }
        return p;
    }
}
namespace solN{
    inline int gz(){
        for(int i=n-1;~i;i--){
            f[i]=ask(0,i);
            if(!f[i]) return i+1;
        }
        return 0;
    }
    inline vec sol(){
        vec p(n,-1);
        int x=gz();p[x]=0;

        set<int>em,S;
        for(int i=0;i<n;i++) if(i^x) em.insert(i);

        for(int i=0;i<x;i++) f[i]=ask(i,n-1);

        vector<pair<int,int>>g;

        S.insert(f[x]);

        for(int i=x+1;i<n;i++) if(f[i]^f[i-1]){
            p[i]=f[i-1];em.erase(i);

            g.push_back({p[i],i});
        }
        f[x]=ask(x,n-1);

        for(int i=0;i<n;i++) S.insert(f[i]);


        for(int i=x-1;~i;i--) if(f[i]^f[i+1]){
            p[i]=f[i+1];em.erase(i);

            g.push_back({p[i],i});
        }

        sort(g.begin(),g.end());

        int l=x,r=x;
        for(auto [x,w]:g){
            int nx=*S.upper_bound(x);
            // cout<<x<<" "<<nx<<"\n";
            if(w<l){
                l=w;
                for(int i=x+1;i<nx;i++){
                    int t=*em.lower_bound(l);em.erase(t);
                    p[t]=i;
                }
            }
            else{
                r=w;
                for(int i=x+1;i<nx;i++){
                    int t=*--em.lower_bound(r+1);em.erase(t);
                    p[t]=i;
                }
            }
        }

        return p;
    }
}
vec perm(int _n){
    n=_n;fill_n(f,n,0);
    if(9<=id&&id<=10) return solA::sol();
    return solN::sol();
}

// int main()
// {
//     fr()
//     ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    
//     return 0;
// }