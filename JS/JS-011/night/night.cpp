#include<bits/stdc++.h>
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,n) rept(i,0,n)
#define vi vector<int>
#define pii pair<int,int>
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(),a.end()
#define F first
#define S second
#define il inline
#define re return
#define db double
#define ld long db
#define de(x) cout<<#x<<"="<<x<<"\n"
#define int long long
using namespace std;
const int MOD=998244353,INF=1000000000000000000;
template<typename T>void Mx(T&x,T y){if(x<y)x=y;}
template<typename T>void Mi(T&x,T y){if(x>y)x=y;}
void FIO(string s=""){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
int pid;
const int N=255;
int n,m,a[N],b[N];
int calc(int l,int m,int r){
    l%=3;m%=3;r%=3;
    if(m==0)re -1;
    if(l==r)re -1;
    if(l==0){
        if(r==1){
            if(m==1)re 1;
            re 0;
        }
        if(m==1)re 0;
        re 1;
    }
    if(l==1){
        if(r==2){
            if(m==1)re 1;
            re 0;
        }
        if(m==1)re 0;
        re 1;
    }
    if(l==2){
        if(r==1){
            if(m==1)re 0;
            re 1;
        }
        if(m==1)re 1;
        re 0;
    }
    re -1;
}
void run(){
    cin>>n>>m;
    rep(i,n)cin>>a[i];
    rep(i,m)cin>>b[i];
    {
        int x=0;
        rep(i,n)x^=a[i];
        rep(i,m)x^=b[i];
        if(x){
            cout<<"No\n";
            re;
        }
    }
    // pid=12;
    if(1<=pid&&pid<=2){
        int d=n-m;
        vi vt(100,0);
        rep(msk,1<<d){
            rep(i,n)vt[i+30]=a[i];
            int l=30,r=30+n-1;
            rep(i,d){
                if((msk>>i)&1){
                    vt[r+1]=vt[l]^vt[l+1];
                    l+=2;r++;
                }
                else{
                    vt[l-1]=vt[r]^vt[r-1];
                    r-=2;l--;
                }
            }
            int fl=1;
            rep(i,m)if(vt[l+i]!=b[i])fl=0;
            if(fl){
                cout<<"Yes\n";
                rep(i,d){
                    if((msk>>i)&1)cout<<"1 ";
                    else cout<<"2 ";
                }
                cout<<"\n";
                re;
            }
        }
        cout<<"No\n";
        re;
    }
    if(m==1){
        cout<<"Yes\n";
        rep(i,n-1)cout<<"1 ";
        cout<<"\n";
        re;
    }
    if(7<=pid&&pid<=11){
        if(m==3){
            cout<<"Yes\n";
            int l=0,r=n-3;
            while(l>1||r>1){
                if(l>1)cout<<"1 ",l-=2,r++;
                if(r>1)cout<<"2 ",r-=2,l++;
            }
            if(l)cout<<"1 ";
            if(r)cout<<"2 ";
            cout<<"\n";
            re;
        }
        if((n-m)%3){
            cout<<"No\n";
            re;
        }
        vi vl;
        int pr=3,ok=1;
        rept(i,3,m){
            int xh=b[i],mp=-1;
            rept(j,pr,n){
                xh^=a[j];
                if(!xh&&(ok||j>pr)&&(j-pr)%3==0){
                    mp=j;break;
                }
            }
            if(mp==-1){
                cout<<"No\n";
                re;
            }
            else{
                if(i==m-1)mp=n-1;
                if(mp>pr)ok=0;
                if(mp>pr)vl.pb(mp-pr+1);
                pr=mp+1;
            }
        }
        cout<<"Yes\n";
        reverse(all(vl));
        for(int i:vl){
            rep(j,i/3-1){
                cout<<"2 2 1 ";
            }
            cout<<"2 2 ";
        }
        rep(i,sz(vl))cout<<"1 ";
        cout<<"\n";
    }
    if(m==2){
        int xh=0;
        rep(i,n){
            int xt=xh;
            for(int j=n-1;j>=i;j--){
                int lc=i,rc=n-j-1,mc=j-i+1;
                if(lc+rc){
                    int ct=calc(lc,mc,rc);
                    if((ct==0&&xt==b[0])||(ct==1&&xt==b[1])){
                        cout<<"Yes\n";
                        while(lc>=2||rc>=2){
                            if(lc>=2)cout<<"1 ",lc-=2,rc++;
                            if(rc>=2)cout<<"2 ",rc-=2,lc++;
                        }
                        if(lc)lc=0,rc=mc;
                        else rc=0,lc=mc;
                        while(lc>=2||rc>=2){
                            if(lc>=2)cout<<"1 ",lc-=2,rc++;
                            if(rc>=2)cout<<"2 ",rc-=2,lc++;
                        }
                        cout<<"\n";
                        re;
                    }
                }
                xt^=a[j];
            }
            xh^=a[i];
        }
        cout<<"No\n";
        re;
    }
    // if(12<=pid&&pid<=16){
    //     int p1=0,p2=0;
    //     while(a[p1]!=1)p1++;
    //     while(b[p2]!=1)p2++;
    //     int rv=0;
    //     if(p1<p2){
    //         reverse(a,a+n);
    //         reverse(b,b+m);
    //         p1=n-3-p1;p2=m-3-p2;
    //         rv=3;
    //     }
    //     int d=(p1-p2+1)/2;
    //     if((n-m+(p1-p2))%3){
    //         cout<<"No\n";
    //         re;
    //     }
    //     vi vl,vr,vd;
    //     int pr=p1-1,ok=1;
    //     for(int i=p2-1;~i;i--){
    //         int xh=b[i],mp=-1;
    //         for(int j=pr;~j;j--){
    //             xh^=a[j];
    //             if(!xh&&(ok||j<pr)&&(pr-j)%3==0){
    //                 mp=j;break;
    //             }
    //         }
    //         if(mp==-1){
    //             cout<<"No3\n";
    //             re;
    //         }
    //         else{
    //             if(i==0&&d==0)mp=0;
    //             if(mp<pr)ok=0;
    //             if(mp<pr)vl.pb(pr-mp+1);
    //             pr=mp-1;
    //         }
    //     }
    //     for(int i=m-1;i>=m-d;i--){
    //         int xh=b[i],mp=-1;
    //         for(int j=pr;~j;j--){
    //             xh^=a[j];
    //             if(!xh&&(pr-j-1)%3==0){
    //                 mp=j;break;
    //             }
    //         }
    //         if(mp==-1){
    //             cout<<"No4\n";
    //             re;
    //         }
    //         else{
    //             if(i==m-d)mp=0;
    //             vd.pb(pr-mp+1);
    //             pr=mp-1;
    //         }
    //     }
    //     pr=p1+3,ok=1;
    //     rept(i,p2+3,m-d){
    //         int xh=b[i],mp=-1;
    //         rept(j,pr,n){
    //             xh^=a[j];
    //             if(!xh&&(ok||j>pr)&&(j-pr)%3==0){
    //                 mp=j;break;
    //             }
    //         }
    //         if(mp==-1){
    //             cout<<"No5\n";
    //             re;
    //         }
    //         else{
    //             if(i==m-1)mp=n-1;
    //             if(mp>pr)ok=0;
    //             if(mp>pr)vr.pb(mp-pr+1);
    //             pr=mp+1;
    //         }
    //     }
    //     reverse(all(vl));
    //     reverse(all(vd));
    //     reverse(all(vr));
    //     cout<<"Yes\n";
    //     for(int i:vr){
    //         rep(_,i/3-1){
    //             cout<<(2^rv)<<" "<<(2^rv)<<" "<<(1^rv)<<" ";
    //         }
    //         cout<<(2^rv)<<" "<<(2^rv)<<" ";
    //     }
    //     for(int i:vr){
    //         cout<<(1^rv)<<" ";
    //     }
    //     for(int i:vd){
    //         rep(_,i/3){
    //             cout<<(1^rv)<<" "<<(1^rv)<<" "<<(2^rv)<<" ";
    //         }
    //         cout<<(1^rv)<<" ";
    //     }
    //     for(int i:vl){
    //         rep(_,i/3-1){
    //             cout<<(1^rv)<<" "<<(1^rv)<<" "<<(2^rv)<<" ";
    //         }
    //         cout<<(1^rv)<<" "<<(1^rv)<<" ";
    //     }
    //     for(int i:vl){
    //         cout<<(2^rv)<<" ";
    //     }
    //     cout<<"\n";
    // }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    FIO("night");
    int T=1;
    cin>>pid>>T;
    while(T--)run();
    re 0;
}