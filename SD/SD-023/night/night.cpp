#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define L(i,l,r) for(int i(l);i<=(r);++i)
#define R(i,r,l) for(int i(r);i>=(l);--i)
using namespace std;
const int N=1e5+10,inf=0x7fffffff,mod=998244353;
int genshin,a[N],b[N],c[N],d[N],tid,s[N],n,m;
namespace subt{
    const int N=500;
    bool f[N][N];
    void main(){
        bool flag=0;
        L(i,1,n){
            L(j,i,n)c[j-i+1]=a[j];
            L(j,1,i-1)c[j+n-i+1]=a[j];
            // L(i,1,n)cerr<<c[i]<<" ";
            // cerr<<'\n';
            L(i,1,n)s[i]=s[i-1]^c[i];
            L(i,0,n)L(j,0,m)f[i][j]=0;
            f[0][0]=1;
            L(i,0,n-1){
                L(k,0,m-1)if(f[i][k]){
                    L(j,i+1,n){ 
                        if(b[k+1]==(s[i]^s[j])){
                            f[j][k+1]=1;
                        }
                    }
                }
            }
            if(f[n][m]){
                flag=1;
                break;
            }
        }
        if(flag){
            cout<<"Yes\n";
        }
        else cout<<"No\n";
    }
};
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>tid>>genshin;
    while(genshin--){
        cin>>n>>m;
        L(i,1,n)cin>>a[i];
        L(i,1,m)cin>>b[i];
        if(n<=16){
            bool flag=0;
            L(s,0,(1<<(n-m))){
                L(i,1,n)c[i]=a[i];
                int len=n;
                L(i,0,n-m-1){
                    if(s>>i&1){
                        L(j,1,len)d[j]=c[j];
                        L(j,2,len-1)c[j]=d[j-1];
                        c[1]=d[len]^d[len-1];
                        --len;
                    }
                    else{
                        L(j,1,len)d[j]=c[j];
                        L(j,1,len-2)c[j]=d[j+2];
                        c[len-1]=d[1]^d[2];
                        --len;
                    }
                }
                bool tmp=1;
                L(i,1,len)if(b[i]!=c[i]){
                    tmp=0;
                    break;
                }
                if(tmp){
                    flag=1;
                    cout<<"Yes\n";
                    L(i,0,n-m-1){
                        if(s>>i&1)cout<<"2 ";
                        else cout<<"1 ";
                    }
                    cout<<'\n';
                    break;
                }
            }
            if(!flag)cout<<"No\n";
        }
        else if(m==1){
            int res=0;
            L(i,1,n)res^=a[i];
            L(i,1,m)res^=b[i];
            if(!res){
                cout<<"Yes\n";
                L(i,1,n-m)cout<<"1 ";
                cout<<'\n';
            }
            else{
                cout<<"No\n";
            }
        }
        else if(m==2){
            L(i,1,n)s[i]=s[i-1]^a[i];
            bool flag=0;
            L(l,1,n){
                L(r,l,n){
                    if(l==1&&r==n)continue;
                    if((r-l+1)%3==0)continue;
                    bool f1=((s[l-1]^s[r])==b[1]&&b[2]==(s[n]^s[l-1]^s[r]));
                    bool f2=((s[l-1]^s[r])==b[2]&&b[1]==(s[n]^s[l-1]^s[r]));
                    if(!f1&&!f2)continue;
                    vector<int>ans;
                    int rt=n,lf=1;
                    while((l-lf>=2)||(rt-r>=2)){
                        if(l-lf>=2){
                            ans.push_back(1);
                            lf+=2;
                            ++rt;
                        }
                        else if(rt-r>=2){
                            ans.push_back(2);
                            rt-=2;
                            --lf;
                        }
                    }
                    auto wk=[&](){
                        flag=1;
                        if(l-lf)lf=0,rt=r-l+1;
                        else rt=0,lf=r-l+1;
                        while(lf>=2||rt>=2){
                            if(lf>=2){
                                ans.push_back(1);
                                lf-=2;
                                ++rt;
                            }
                            else if(rt>=2){
                                ans.push_back(2);
                                rt-=2;
                                ++lf;
                            }
                        }
                        cout<<"Yes\n";
                        for(auto x:ans)cout<<x<<" ";
                        cout<<'\n';
                    };
                    if((l-lf==0)||(rt-r==0)){
                        if(l-lf){
                            if((r-l+1)%3==1){
                                if(f2){
                                    wk();
                                    break;
                                }
                            }
                            else{
                                if(f1){
                                    wk();
                                    break;
                                }
                            }
                        }
                        else{
                            if((r-l+1)%3==1){
                                if(f1){
                                    wk();
                                    break;
                                }
                            }
                            else{
                                if(f2){
                                    wk();
                                    break;
                                }
                            }
                        }
                    }
                }
                if(flag)break;
            }
            if(!flag){
                cout<<"No\n";
            }
        }
        else{
            subt::main();
            // cout<<"Yes\n";
        }
    }
    cerr<<fixed<<setprecision(4)<<(double)clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
