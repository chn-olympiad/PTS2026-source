#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(ll i=a;i<=b;i++)
#define rrep(i, a, b) for(ll i=a;i>=b;i--)
const ll N=4009, INF=1e16;
ll c, T;
ll n, k;
string s;
bool f[N][N][2][2];
ll ans=0;
struct stat{
    ll i, j;bool ty1, ty2;ll ck;
}fro[N][N][2][2];

void solve1(){
    //f[i][j][0/1][0/1]表示后i项，已经构建了j个更小的字符串，授权是否有过中断,第后i向是否授权(要求前一项可以中断)的情况是否可能
   
    rep(i, 0, k+1){
        rep(j, 0, k){
            f[i][j][0][0]=f[i][j][1][0]=f[i][j][0][1]=f[i][j][1][1]=0;
            fro[i][j][0][0]=fro[i][j][1][0]=fro[i][j][0][1]=fro[i][j][1][1]=(stat){0,0,0,0,0};

        }
    }
    f[0][0][0][0]=1;ans=INF;
    stat ansfrom;
    ll adds=0;
    rep(i, 0, k+1){
        rep(j, 0, k){
            //1.第i+1项不授权
            if(j+min(i+1, n-1)<=k){
                rep(ty, 0, 1)rep(ty2, 0, 1){
                    if(f[i][j][ty][ty2]){
                        ll nty=ty;if(i+1>n-1)nty=1;
                        fro[i+1][j+min(i+1, n-1)][nty][0]=(stat){i,j,(bool)ty,(bool)ty2, 1};
                        f[i+1][j+min(i+1, n-1)][nty][0]=1;
                    }
                }
            }
            //2.第i+1项延续授权
            if(j+i+1<=k)rep(ty, 0, 1){if(f[i][j][ty][1]){f[i+1][j+i+1][ty][1]=1;fro[i+1][j+i+1][ty][1]=(stat){i,j,(bool)ty,(bool)1, 2};}}
            //3.第i+1项建立新的授权
            if(j+i*n+(n+1)*n/2<=k)rep(ty, 0, 1)if(f[i][j][ty][0]){
                f[i+n][j+i*n+(n+1)*n/2][ty][1]=1;fro[i+n][j+i*n+(n+1)*n/2][ty][1]=(stat){i,j,(bool)ty,(bool)0, 3};
            }
            if(j==k&&f[i][j][1][0]){if(i<ans){ans=i;adds=0;ansfrom=(stat){i, j, 1, 0, 0};}}
            if(j==k&&f[i][j][1][1]){if(i<ans){ans=i;adds=0;ansfrom=(stat){i, j, 1, 1, 0};}}
            rep(s, 1, n-1){
                //追加授权
                if(j+s*i+(1+s)*s/2==k&&f[i][j][1][0]){
                    if(i+s<ans){
                        ans=i+s;ansfrom=(stat){i, j, 1, 0, 0};
                        adds=s;
                    }
                }
                
            }
        }
    }
    // cout << f[1][1][0][1] << endl;
    if(ans==INF){
        cout << "Impossible" << endl;
    }else{
        // cout << ans << endl;
        string res;rep(i, 1, ans)res+="1";
        if(adds){res[ans-adds]='0';}
        stat cur=ansfrom;
        while(cur.i>0){
            stat tmp=fro[cur.i][cur.j][cur.ty1][cur.ty2];
            // cout << cur.ty1 << ' ' << tmp.ty1 << endl;
            // cout << f[cur.i][cur.j][cur.ty1][cur.ty2] << ' ' << cur.i << endl;
            // if(tmp.i==0){
                
                // cout << cur.i << ' ' << cur.j << ' ' << cur.ty1 << ' ' << cur.ty2 << ' ' << tmp.ck << endl;

            //     cout << tmp.i << ' ' << tmp.j << ' ' << tmp.ty1 << ' ' << tmp.ty2 << ' ' << tmp.ck << endl;
            // }
            // if(tmp.ck==1){
            //     cout << "!!!!!!!!" << endl;
            // }
            if(tmp.ck==2){
                res[cur.i-n]='0';
            }else if(tmp.ck==3){
                res[tmp.i]='0';
            }
            // if(cur.i==tmp.i+1&&cur.j==tmp.j+min(n-1, tmp.i+1)&&)
            cur=tmp;
            
        }
        for(ll i=0;i<ans-i-1;i++){
            swap(res[i], res[ans-i-1]);
        }
        cout << res << endl;


        // ll cnt=0;
        // bool nofind=1;
        // rep(i, 0, ans-1){
        //     rep(j, i, ans-1){
        //         string tmp="";
        //         rep(k, i, j){
        //             tmp+=res[k];
        //         }
        //         // cout << i << ' ' << j << ' ' << tmp << endl;
        //         if(tmp<s)cnt++;
        //         if(tmp==s)nofind=0;
        //         // cout << tmp << endl;
        //     }
        // }
        // if(cnt!=k||nofind){
        //     cout << "ERROR!!!!!" << endl;
        //     cout << cnt << endl;
        // }else{
        //     cout << "OK" << endl;
        // }
    }
}
void solve(){
    rep(le, n, 15){
        string str="";rep(i, 1, le)str+='1';
        for(ll st=0;st<(1LL<<le);st++){
            rep(i, 0, le-1){
                if((st>>i)&1){
                    str[i]='1';
                }else{
                    str[i]='0';
                }
            }
            // if(le==2){
            //     cout << str << endl;
            // }
            ll cnt=0;
            bool nofind=1;
            rep(i, 0, le-1){
                rep(j, i, le-1){
                    string tmp="";
                    rep(k, i, j){
                        tmp+=str[k];
                    }
                    // if(str=="10"&&i==1){
                    //     cout << "t" << tmp << endl;
                    //     cout << s << endl;
                    //     if(tmp<s){
                    //         cout << "y";
                    //     }
                    // }
                    if(tmp<s)cnt++;
                    if(tmp==s)nofind=0;
                }
            }
            // if(le==2){
            //     cout << cnt << endl;
            // }
            if(cnt==k&&nofind==0){
                cout << str << endl;
                return;
            }
        }
    }
    cout << "Impossible" << endl;
}
ll g[N];//g[i]得到i个严格小串的最小代价
ll gfr[N];
ll calc(ll le){
    if(le<n){
        return le*(le+1)/2;
    }else{
        return (n-1)*le-(n-1)*(n-2)/2;
    }
}
void solve0(){
    // rep(i, 1, 10){
    //     cout << calc(i) << endl;
    // }
    fill(g, g+k+5, INF);
    rep(i, n, k){
        if(calc(i)>k)break;
        g[calc(i)]=i;
    }
    rep(i, 1, k){
        if(calc(i)>k)break;
        ll cnt=calc(i);
        rep(j, cnt, k){
            if(g[j-cnt]+i<g[j]){
                g[j]= g[j-cnt]+i+1;
                gfr[j]=i;
            }
            // g[j]=min(g[j], g[j-cnt]+i);
        }
    }
    if(g[k]==INF){
        cout << "Impossible" << endl;
        return;
    }
    string res="";
    ll cur=k;
    while(gfr[cur]){
        rep(i, 1, gfr[cur])res+='0';
        res+='1';
        ll cnt=calc(gfr[cur]);
        cur-=cnt;
    }
    rep(i, n, k){
        if(calc(i)==cur){
            rep(sss, 1, i)res+='0';
            break;
        }
    }
    cout << res << endl;

    // ans=res.size();
    //  ll cnt=0;
    //     bool nofind=1;
    //     rep(i, 0, ans-1){
    //         rep(j, i, ans-1){
    //             string tmp="";
    //             rep(k, i, j){
    //                 tmp+=res[k];
    //             }
    //             // cout << i << ' ' << j << ' ' << tmp << endl;
    //             if(tmp<s)cnt++;
    //             if(tmp==s)nofind=0;
    //             // cout << tmp << endl;
    //         }
    //     }
    //     if(cnt!=k||nofind){
    //         cout << "ERROR!!!!!" << endl;
    //         cout << cnt << endl;
    //     }else{
    //         cout << "OK" << endl;
    //     }

}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    while(T--){
        cin >> n >> k;
        cin >> s;
        ll all1=1, all0=1;
        for(char ch:s){
            if(ch=='0')all1=0;
            if(ch=='1')all0=0;
        }
        if(all1){
            solve1();
        }else if(all0){
            solve0();
        }else{
            solve();
        }
    }
    return 0;
}
//最会送分的一集（没那么不会送）
