#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define N 210
int tc,T,n,k,len,f[2010][2010][2],val[2010];
int pre[2010][2010][2];
string ss;
char s[101114],c[101114],ans[101114];
void chk(int l){
    if(l>=len)return;
    if(l<n)return;
    bool fl=0;
    rep(i,1,l-n+1){
        string tmp="";
        rep(j,i,i+n-1)tmp+=c[j];
        if(tmp==ss){fl=1;break;}
    }
    if(!fl)return;
    int cnt=0;
    rep(i,1,l){
        string tmp="";
        rep(j,i,l){
            tmp+=c[j];
            if(tmp<ss)cnt++;
        }
    }
    if(cnt==k){
        rep(i,1,l){ans[i]=c[i];}
        len=l;
    }
}
void dfs(int x){
    chk(x);
    if(x==15)return;
    c[x+1]='0';
    dfs(x+1);
    c[x+1]='1';
    dfs(x+1);
}
void solve(){
    cin>>n>>k;
    rep(i,1,n)cin>>s[i];
    ss="";rep(i,1,n)ss+=s[i];
    if(1<=tc&&tc<=3){
        len=16;
        dfs(0);
        if(len==16){
            cout<<"Impossible\n";
        }
        else{
            rep(i,1,len)cout<<ans[i];
            cout<<'\n';
        }
        return;
    }
    if(4<=tc&&tc<=6){
        int cnt=n*(n+1)/2-1;
        if(cnt>k){cout<<"Impossible\n";return;}
        k-=cnt;
        val[0]=0;
        rep(i,1,2000)val[i]=val[i-1]+min(n-1,i);
        rep(i,0,2000)rep(j,0,2000)f[i][j][0]=f[i][j][1]=pre[i][j][0]=pre[i][j][1]=0;
        rep(i,n,2000)if(val[i]-cnt<=k)f[i][val[i]-cnt][0]=1;
        rep(i,n,2000)rep(j,0,2000){
            if(f[i][j][0]){
                f[i+1][j][1]=1;
                pre[i+1][j][1]=i;
            }
            if(f[i][j][1]){
                rep(l,1,2000-i){
                    if(j+val[l]<=k){
                        f[i+l][j+val[l]][0]=1;
                        pre[i+l][j+val[l]][0]=i;
                    }
                }
            }
        }
        int px=2001;
        rep(i,n,2000){
            if(f[i][k][0]==1){px=i;break;}
        }
        if(px==2001){cout<<"Impossible\n";return;}
        rep(i,1,px)ans[i]='0';
        len=px;
        int op=0,lft=k;
        while(val[px]-cnt!=lft){
            if(op)ans[px]='1';
            int nxt=pre[px][lft][op];
            if(!op)lft-=val[px-nxt];
            px=nxt;
            op^=1;
        }
        rep(i,1,len)cout<<ans[i];
        cout<<'\n';
        return;
    }
    if(7<=tc&&tc<=9){
        val[0]=0;
        rep(i,1,2000)val[i]=val[i-1]+min(n-1,i);
        rep(i,0,2000)rep(j,0,2000)f[i][j][0]=f[i][j][1]=pre[i][j][0]=pre[i][j][1]=0;
        rep(i,1,2000){if(val[i]<=k)f[i][val[i]][0]=1;}
        f[0][0][0]=1;
        rep(i,1,2000)rep(j,0,2000){
            if(f[i][j][0]){
                f[i+1][j][1]=1;
                pre[i+1][j][1]=i;
            }
            if(f[i][j][1]){
                rep(l,1,2000-i){
                    if(j+val[l]<=k){
                        f[i+l][j+val[l]][0]=1;
                        pre[i+l][j+val[l]][0]=i;
                    }
                }
            }
        }
        int px=101114,py,plft;
        rep(x,0,2000){
            rep(len,0,2000){
                int adds=(len)*(x+n)+n*x+(n)*(n+1)/2-1+(x+1)*x/2;
                if(adds>k)continue;
                if(f[len][k-adds][0]){
                    if(x+n+len<px){
                        px=x+n+len;
                        py=len;
                        plft=k-adds;
                    }
                }
            }
        }
        if(px==101114){
            cout<<"Impossible\n";
            return;
        }
        rep(i,1,px)ans[i]='0';
        int x=px-py-n;
        rep(i,x+1,px-py)ans[i]='1';
        len=px;
        px=py;
        int op=0,lft=plft;
        while(val[px-x]!=lft){
            if(op)ans[px+x+n]='1';
            int nxt=pre[px][lft][op];
            if(!op)lft-=val[px-nxt];
            px=nxt;
            op^=1;
        }
        rep(i,1,len)cout<<ans[i];
        cout<<'\n';
        return;
    }
    cout<<"Impossible\n";
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>tc>>T;
    while(T--)solve();
}