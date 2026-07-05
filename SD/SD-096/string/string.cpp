#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define pob pop_back
#define beg begin
#define all(x) beg(x),end(x)
#define allt(x,y,z) beg(x)+y,beg(x)+z
#define ef emplace_front
#define pf push_front
#define pof pop_front
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define ull unsigned long long
int C,_;
namespace sub1{
    bool check(){
        return C<=3;
    }
    void solve(){
        for(;_--;){
            int n,k;
            cin>>n>>k;
            string s;
            cin>>s;
            int ss=0;
            per(i,n-1,0) ss*=2,ss+=s[i]-'0';
            // auto comp=[&](int m){
            //     rep()
            // };
            rep(len,n,15){
                rep(S,0,(1<<len)-1){
                    int ok=0;
                    rep(i,0,len-n){
                        if(((S>>i)&((1<<n)-1))==ss){
                            ok=1;
                            break;
                        }
                    }
                    if(!ok) continue;
                    int res=0;
                    rep(l,0,len-1){
                        string sr="";
                        rep(r,l,len-1){
                            int ms=((S>>r)&1);
                            sr+=((ms)+'0');
                            if(sr>=s) break;
                            res++;
                        }
                        // if(res>k) break;
                    }
                    // if(len==6){
                    //     cerr<<"msk: ";
                    //     rep(i,0,len-1){
                    //         cerr<<((S>>i)&1);
                    //     }
                    //     cerr<<",res="<<res<<"\n";
                    // }
                    if(res==k){
                        rep(i,0,len-1){
                            cout<<((S>>i)&1);
                        }
                        cout<<"\n";
                        goto ed;
                    }
                }
            }
            cout<<"Impossible\n";
            ed:;
        }
    }
}
namespace sub2{
    bool check(){
        return C>3&&C<=6;
    }
    int f[3005][2];
    int pre[3005][2];
    int mp[3005];
    int n,k; 
    int calc(int x){
        if(x<n) return x*(x+1)/2;
        return x*(x+1)/2-(1+(x-n+1))*((x-n+1))/2;
    }
    void solve(){
        for(;_--;){
            string s;
            cin>>n>>k>>s;
            if(n==1){
                cout<<"Impossible\n";
                continue;
            }
            for(int j=1;calc(j)<=k;j++){
                mp[calc(j)]=j;
            }
            rep(i,0,k){
                f[i][0]=f[i][1]=INT_MAX/4;
                pre[i][0]=pre[i][1]=0;
            }
            f[0][0]=0;
            rep(i,0,k){
                for(int j=1;i+calc(j)<=k;j++){
                    if(j<n){
                        if(f[i][0]+j+1<f[i+calc(j)][0]){
                            f[i+calc(j)][0]=f[i][0]+j+1;
                            pre[i+calc(j)][0]=i*2+0;
                        }
                        if(f[i][1]+j+1<f[i+calc(j)][1]){
                            f[i+calc(j)][1]=f[i][1]+j+1;
                            pre[i+calc(j)][1]=i*2+1;
                        }
                    }else{
                        if(f[i][0]+j+1<f[i+calc(j)][1]){
                            f[i+calc(j)][1]=f[i][0]+j+1;
                            pre[i+calc(j)][1]=i*2+0;
                        }
                        if(f[i][1]+j+1<f[i+calc(j)][1]){
                            f[i+calc(j)][1]=f[i][1]+j+1;
                            pre[i+calc(j)][1]=i*2+1;
                        }
                    }
                }
            }
            if(f[k][1]<=INT_MAX/5){
                string ans;
                int x=k;
                int y=1;
                for(;x;){
                    int px=pre[x][y]/2;
                    int py=pre[x][y]%2;
                    ans+="1";
                    ans+=string(mp[x-px],'0');
                    x=px;
                    y=py;
                }
                cout<<ans.substr(1)<<"\n";
            }else{
                cout<<"Impossible\n";
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>_;
    if(sub1::check()) sub1::solve();
    else 
    if(sub2::check()) 
    sub2::solve();
}
/*

0 1
3 9
101
*/