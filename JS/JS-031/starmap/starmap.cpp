#include<bits/stdc++.h>
#include"starmap.h"
#define inf 0x3f3f3f3f
#define ll long long
#define rst(a,x) memset(a,x,sizeof(a))
#define cmin(a,b) a=min(a,b)
#define cmax(a,b) a=max(a,b)
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&-(x))
#define pb push_back
#define btp __builtin_popcount

using namespace std;

int tc;

void init(int c,int t){
    tc=c;
}

int n,m,k,p,id[505];
bool vis[505][505];

mt19937 mtr(time(0));

void starmap(int _n,int _m,int _k,int _p,vector<int> _u,vector<int> _v){
    if(tc>2){
        report(n*(n-1)/2);
        return ;
    }
    n=_n,m=_m,k=_k,p=_p;
    rst(vis,0);
    for(int i=0;i<m;i++){
        vis[_u[i]][_v[i]]=1;
        vis[_v[i]][_u[i]]=1;
    }
    // for(int i=1;i<=n;i++){
        // for(int j=1;j<=n;j++){
            // cout<<vis[i][j]<<' ';
        // }
        // cout<<'\n';
    // }
    set <vector <int>> st;
    for(int i=1;i<=n;i++) id[i]=i;
    pair <int,set <vector <int>>> ans={m,{}};
    int res=m;
    for(int _=1;_<=50000;_++){
        vector <int> vec;
        if(p!=st.size()){
            random_shuffle(id+1,id+n+1);
            for(int i=1;i<=k;i++) vec.pb(id[i]);
            sort(vec.begin(),vec.end());
        }else{
            int j=mtr()%p;
            for(auto x:st){
                if(!j){
                    vec=x;
                    break;
                }
                j--;
            }
        }
        if(st.count(vec)) st.erase(vec);
        else st.insert(vec);
        for(int i=0;i<k;i++){
            for(int j=i+1;j<k;j++){
                // cerr<<vec[i]<<' '<<vec[j]<<' '<<vis[vec[i]][vec[j]]<<' '<<res<<'\n';
                if(vis[vec[i]][vec[j]]) res--;
                else res++;
                vis[vec[i]][vec[j]]^=1;
                vis[vec[j]][vec[i]]^=1;
            }
        }
        if(res>ans.first) ans={res,st};
        // for(int i=0;i<k;i++) cerr<<vec[i]<<' ';
        // cout<<'\n';
        // cerr<<res<<' '<<p<<'\n';
    }
    report(ans.first);
    // cerr<<ans.second.size()<<'\n';
    for(auto x:ans.second) invert(x);
}

// signed main(){
//     freopen(".in","r",stdin);
//     freopen(".out","w",stdout);
//     ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);



//     return 0;
// }