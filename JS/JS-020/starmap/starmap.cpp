#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define mxn 300003
#define md 1000000007
#define pb push_back
#define mkp make_pair
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
void init(int c,int t){
    return;
}
bool b[502][502];
int t,tt,mx,ans,f[mxn],d[502],id[502][502];
vector<int>sd,ss;
bool v[mxn];
void dfs(int x,int s){
    if(ans==mx)return;
    int c=__builtin_popcount(s);
    if(c>ans){
        sd=ss;
        ans=c;
    }
    if(x<=0)return;
    rep(i,1,tt)if(!v[i]){
        int s1=s^f[i];
        if(__builtin_popcount(s1)<=c)continue;
        ss.pb(f[i]),v[i]=1;
        dfs(x-1,s1);
        ss.pop_back(),v[i]=0;
    }
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    if(k==3){
        rep(i,2,n)rept(j,1,i)b[i][j]=0;
        rept(i,0,m){
            int x=u[i],y=v[i];
            b[y][x]=1;
        }
        vector<vector<int>>st;
        while(p){
            bool fl=1;
            rep(x,3,n)rept(y,2,x)rept(z,1,y){
                int c=0;
                if(b[x][y])c--;
                else c++;
                if(b[x][z])c--;
                else c++;
                if(b[y][z])c--;
                else c++;
                if(c>0){
                    b[x][y]^=1;
                    b[x][z]^=1;
                    b[y][z]^=1;
                    fl=0;
                    st.pb({x,y,z});
                }
            }
            p--;
            // rept(s,0,1<<n)if(__builtin_popcount(s)==k){
            //     t=0;
            //     rept(i,0,n)if((s>>i)&1)d[++t]=i+1;
            //     int c=0;
            //     rep(i,2,t)rept(j,1,i){
            //         if(b[d[i]][d[j]])c--;
            //         else c++;
            //     }
            //     if(c>0){
            //         rep(i,2,t)rept(j,1,i){
            //             b[d[i]][d[j]]^=1;
            //             b[d[j]][d[i]]^=1;
            //         }
            //         fl=0;
            //     }
            // }
            if(fl)break;
        }
        int ans=0;
        rep(i,1,n)rept(j,1,i)if(b[i][j])ans++;
        report(ans);
        for(auto i:st)invert(i);
        return;
    }
    if(n<=8){
        t=0;
        rep(i,1,n){
            rept(j,1,i){
                id[i][j]=id[j][i]=t++;
            }
        }
        tt=0;
        rept(s,0,1<<n)if(__builtin_popcount(s)==k){
            t=0;
            rept(i,0,n)if((s>>i)&1)d[++t]=i+1;
            int s1=0;
            rep(i,1,t)rept(j,1,i)s1|=1<<id[d[i]][d[j]];
            f[++tt]=s1;
        }
        rep(i,1,n)rep(j,1,n)b[i][j]=0;
        rept(i,0,m){
            int x=u[i],y=v[i];
            b[x][y]=b[y][x]=1;
        }
        int s=0;
        ans=0;
        rep(i,1,n)rept(j,1,i)if(b[i][j])s|=1<<id[i][j];
        int rr=(k*(k-1)/2)&1?n*(n-1)/2:(n*(n-1)/2-m)&1?n*(n-1)/2-1:n*(n-1)/2;
        if(!(k&1)){
            mx=rr;
        }else{
            rep(i,1,n)rep(j,1,n)b[i][j]=0;
            rept(i,0,m){
                int x=u[i],y=v[i];
                b[x][y]=b[y][x]=1;
            }
            mx=n*(n-1)/2;
            int c=0;
            rep(i,1,n){
                int c1=0,c2=0;
                rep(j,1,n)if(i!=j){
                    if(b[i][j])c2++;
                    else c1++;
                }
                if(c1&1)c++;
            }
            mx-=(c+1)>>1;
            mx=min(mx,rr);
        }
        // cout<<c<<'\n';
        dfs(p,s);
        report(ans);
        for(int i:sd){
            set<int>s;
            rep(x,1,n)rept(y,1,x)if((i>>id[x][y])&1)s.insert(x),s.insert(y);
            vector<int>rp;
            for(int i:s)rp.pb(i);
            invert(rp);
        }
        // vector<vector<int>>st;
        // rept(i,0,n){
        //     int cnt=p;
        //     while(cnt>0){
        //         bool fl=1;
        //         rept(s,0,1<<n)if((s>>i)&1&&__builtin_popcount(s)==k){
        //             t=0;
        //             rept(i,0,n)if((s>>i)&1)d[++t]=i+1;
        //             int c=0;
        //             rep(i,2,t)rept(j,1,i){
        //                 if(b[d[i]][d[j]])c--;
        //                 else c++;
        //             }
        //             if(c>=0){
        //                 rep(i,2,t)rept(j,1,i){
        //                     b[d[i]][d[j]]^=1;
        //                     b[d[j]][d[i]]^=1;
        //                 }
        //                 fl=0;
        //             }
        //         }
        //         cnt--;
        //         if(fl)break;
        //     }
        // }
        // int ans=0;
        // rep(i,1,n)rept(j,1,i)if(b[i][j])ans++;
        // report(ans);
        // for(auto i:st)invert(i);
        return;
    }
    // if(n<=18){
    //     vector<vector<int>>st;
    //     rep(i,1,p){
    //         int mx=-1,v=-1;
    //         rept(s,0,1<<n)if(__builtin_popcount(s)==k){
    //             t=0;
    //             rept(i,0,n)if((s>>i)&1)d[++t]=i+1;
    //             int c=0;
    //             rep(i,2,t)rept(j,1,i){
    //                 if(b[d[i]][d[j]])c--;
    //                 else c++;
    //             }
    //             if(c>mx){
    //                 mx=c;
    //                 v=s;
    //             }
    //         }
    //         if(v==-1)break;
    //         t=0;vector<int>vl;
    //         rept(i,0,n)if((v>>i)&1)d[++t]=i+1,vl.pb(i+1);
    //         st.pb(vl);
    //         rep(i,2,t)rept(j,1,i){
    //             b[d[i]][d[j]]^=1;
    //             b[d[j]][d[i]]^=1;
    //         }
    //     }
    //     int ans=0;
    //     rep(i,1,n)rept(j,1,i)if(b[i][j])ans++;
    //     report(ans);
    //     for(auto i:st)invert(i);
    //     return;
    // }
    // rept(i,0,1<<n)f[i]=0;
    // rep(i,1,n)rep(j,1,n)b[i][j]=0;
    // rept(i,0,m){
    //     int x=u[i],y=v[i];
    //     b[x][y]=b[y][x]=1;
    // }
    // rept(i,1,1<<n){
    //     rept(x,1,n)rept(y,0,x)if(b[x+1][y+1]){
    //         if((i>>x)&1&&(i>>y)&1){
    //             f[i]=max(f[i],f[i^(1<<x)^(1<<y)]+1);
    //         }
    //     }
    // }
    // report(n*(n-1)/2-f[(1<<n)-1]);//f[(1<<n)-1]
    // report(n*(n-1)/2);
    // return;
    int mx=(k*(k-1)/2)&1?n*(n-1)/2:(n*(n-1)/2-m)&1?n*(n-1)/2-1:n*(n-1)/2;
    if(!(k&1)){
        report(mx);
        return;
    }
    rep(i,1,n)rep(j,1,n)b[i][j]=0;
    rept(i,0,m){
        int x=u[i],y=v[i];
        b[x][y]=b[y][x]=1;
    }
    int ans=n*(n-1)/2,c=0;
    rep(i,1,n){
        int c1=0,c2=0;
        rep(j,1,n)if(i!=j){
            if(b[i][j])c2++;
            else c1++;
        }
        if(c1&1)c++;
    }
    // cout<<c<<'\n';
    ans-=(c+1)>>1;
    report(min(ans,mx));
}