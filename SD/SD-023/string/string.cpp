#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define L(i,l,r) for(int i(l);i<=(r);++i)
#define R(i,r,l) for(int i(r);i>=(l);--i)
using namespace std;
const int N=1e5+10,inf=0x7fffffff,mod=998244353;
int tid,genshin;
int n,K;
int s[N],t[N];
namespace sub2{
    const int N=3010;
    int f[N][2];
    pii pre[N][2];
    inline int calc(int len){
        if(len>=n)
            return len*(n-1)-(n-1)*(n-2)/2;
        else
            return len*(len+1)/2;
    }
    void main(){
        L(i,0,K)f[i][0]=f[i][1]=inf;
        f[0][0]=-1;
        L(i,0,K){
            L(j,1,K){
                int nxt=i+calc(j);
                if(nxt>K)break;
                if(j>=n){
                    if(f[i][0]+j+1<f[nxt][1]){
                        f[nxt][1]=f[i][0]+j+1;
                        pre[nxt][1]={i,0};
                    }
                }
                else{
                    if(f[i][0]+j+1<f[nxt][0]){
                        f[nxt][0]=f[i][0]+j+1;
                        pre[nxt][0]={i,0};
                    }
                }
                if(f[i][1]+j+1<f[nxt][1]){
                    f[nxt][1]=f[i][1]+j+1;
                    pre[nxt][1]={i,1};
                }
            }
        }
        if(f[K][1]!=inf){
            int u=K,v=1;
            vector<int>ans;
            while(u!=0){
                auto [pu,pv]=pre[u][v];
                int len=f[u][v]-f[pu][pv]-1;
                L(i,1,len)ans.push_back(0);
                ans.push_back(1);
                u=pu,v=pv;
            }
            ans.pop_back();
            for(auto x:ans)cout<<x;
            cout<<'\n';
        }
        else{
            cout<<"Impossible\n";
        }
    }
};
namespace sub3{
    // const int N=2010;
    // bitset<N>f[N][2],g[N][2];
    // void main(){
    //     int lst=n*(n+1)/2-1;
    //     if(K<lst){
    //         cout<<"Impossible\n";
    //     }
    //     else{
    //         bool flag=1;
    //         f[0][0]=1;
    //         L(i,1,K){
    //             L(j,0,i-1){
    //                 g[j][0]=f[j][0],g[j][1]=f[j][1];
    //                 f[j][0].reset(),f[j][1].reset();
    //             }
    //             L(j,0,i-1){
    //                 if(j+1<n){
    //                     f[j+1][0]|=(g[j][0]<<i);
    //                     f[j+1][1]|=(g[j][1]<<i);
    //                 }
    //                 else{
    //                     f[j+1][1]|=(g[j][0]<<(n-1));
    //                     f[j+1][1]|=(g[j][1]<<(n-1));
    //                 }
    //                 f[0][0]|=(g[j][0]<<i);
    //                 f[0][1]|=(g[j][1]<<i);
    //             }
    //             L(j,0,i){
    //                 if(f[j]._Find_first()>K){
    //                     flag=0;
    //                     break;
    //                 }
    //                 if(f[j][K]){
    //                     flag=1;
    //                     break;
    //                 }
    //             }
    //         }
    //         vector<array<int,3> >ok;
    //         if(flag){

    //         }
    //         else{
    //             cout<<"Impossible\n";
    //         }
    //     }
    // }
};
template<int N>struct Trie{
    int ch[N][2],top,siz[N],ss[N];
    int newid(){
        int t=++top;
        siz[t]=ch[t][0]=ch[t][1]=ss[t]=0;
        return t;
    }
    void clear(){
        top=1,ch[1][0]=ch[1][1]=0,siz[1]=ss[1]=0;
    }
    void insert(string s){
        int k=1;
        for(auto c:s){
            if(!ch[k][c-'0'])
                ch[k][c-'0']=newid();
            k=ch[k][c-'0'];
        }
        ++siz[k];
    }
    void dfs(int u){
        if(ch[u][0]){
            dfs(ch[u][0]);
            siz[u]+=siz[ch[u][0]];
        }
        if(ch[u][1]){
            dfs(ch[u][1]);
            siz[u]+=siz[ch[u][1]];
        }
        if(u==1)siz[u]=0;
    }
    void dfs1(int u){
        if(ch[u][0])
            dfs1(ch[u][0]);
        if(ch[u][1])
            dfs1(ch[u][1]);
        ss[u]=ss[ch[u][0]]+ss[ch[u][1]]+siz[u];
    }
};
Trie<N>T;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>tid>>genshin;
    while(genshin--){
        cin>>n>>K;
        L(i,1,n){
            char c;
            cin>>c;
            s[i]=c-'0';
        }
        if(tid<=3){
            bool ans=0;
            L(len,n,15){
                L(i,0,(1<<len)-1){
                    L(j,0,len-1){
                        if(i>>j&1)t[j+1]=1;
                        else t[j+1]=0;
                    }
                    T.clear();
                    L(i,1,len){
                        string s="";
                        L(j,i,len)s+=('0'+t[j]);
                        T.insert(s);
                    }
                    T.dfs(1);
                    T.dfs1(1);
                    int k=1,sum=0;
                    bool flag=1;
                    L(i,1,n){
                        if(!T.ch[k][s[i]]){
                            flag=0;
                            break;
                        }
                        if(s[i]==0)
                            sum+=T.siz[k];
                        else
                            sum+=T.ss[T.ch[k][0]],sum+=T.siz[k];
                        k=T.ch[k][s[i]];
                    }
                    if(flag){
                        if(sum==K){
                            ans=1;
                            L(j,1,len)cout<<t[j];
                            cout<<'\n';
                        }
                    }
                    if(ans)break;
                }
                if(ans)break;
            }
            if(!ans){
                cout<<"Impossible\n";
            }
        }
        else if(tid<=6){
            sub2::main();
        }
        // else if(tid<=9){
        //     sub3::main();
        // }
        else{
            cout<<"Impossible\n";
        }
    }   
    cerr<<fixed<<setprecision(4)<<(double)clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
