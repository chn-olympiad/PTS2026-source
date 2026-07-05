#include<bits/stdc++.h>
using namespace std;
int n,k;
const int N=205;
bitset<N>s;
bitset<N>t;
const int K=2005;
int f[K];
int v[K],w[K];
bool ffr[K][K];
int w0v[K];
const int Inf=1e9+8;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int Tc,Ts;
    char chin;
    bool feq;
    int cnt;
    bool fdiff;
    bool fans;
    int vcur;
    int nit;
    for(cin>>Tc>>Ts;Ts;--Ts){
        cin>>n>>k;
        for(int i=1;i<=n;++i){
            cin>>chin;
            s[i]=chin-'0';
        }
        if(Tc<=3){
            fans=0;
            for(int m=n;m<=15;++m){
                for(int tzh=0;tzh<(1<<m);++tzh){
                    for(int j=1;j<=m;++j){
                        t[j]=tzh>>(j-1)&1;
                    }
                    feq=0;
                    cnt=0;
                    for(int jl=1;jl<=m;++jl){
                        fdiff=0;
                        for(int jr=jl;jr<=m&&jr-jl+1<=n;++jr){
                            if(t[jr]<s[jr-jl+1]){
                                cnt+=m-jl+1;
                                fdiff=1;
                                break;
                            }
                            else if(t[jr]>s[jr-jl+1]){
                                cnt+=jr-jl;
                                fdiff=1;
                                break;
                            }
                        }
                        if(fdiff){
                            continue;
                        }
                        if(m-jl+1<n){
                            cnt+=m-jl+1;
                        }
                        else if(m-jl+1>=n){
                            cnt+=n-1;
                            feq=1;
                        }
                        if(cnt>k){
                            break;
                        }
                    }
                    if(feq&&cnt==k){
                        fans=1;
                        for(int j=1;j<=m;++j){
                            cout<<t[j];
                        }
                        cout<<'\n';
                        break;
                    }
                }
                if(fans){
                    break;
                }
            }
            if(!fans){
                cout<<"Impossible\n";
            }
            continue;
        }
        else if(Tc<=6){
            vcur=0;
            nit=1;
            for(int i=0;i<=k;++i){
                f[i]=Inf;
                ffr[0][i]=0;
                w0v[v[i]]=0;
            }
            for(int&i=nit;;++i){
                vcur+=min(i,n-1);
                v[i]=vcur;
                if(v[i]>k){
                    --nit;
                    break;
                }
                if(i>=n){
                    f[v[i]]=i;
                    ffr[0][v[i]]=1;
                    w0v[v[i]]=i;
                }
                w[i]=i+1;
            }
            for(int Iit=1;Iit<=nit;++Iit){
                for(int V=k;V>=0;--V){
                    if(V>=v[Iit]&&f[V-v[Iit]]+w[Iit]<f[V]){
                        f[V]=f[V-v[Iit]]+w[Iit];
                        ffr[Iit][V]=1;
                    }
                    else{
                        ffr[Iit][V]=0;
                    }
                }
            }
            if(f[k]==Inf){
                cout<<"Impossible\n";
                continue;
            }
            vcur=k;
            for(int Iit=nit;Iit>=0;--Iit){
                if(!ffr[Iit][vcur]){
                    continue;
                }
                if(Iit==0){
                    for(int oi=1;oi<=w0v[vcur];++oi){
                        cout<<'0';
                    }
                }
                else{
                    for(int oi=1;oi<=Iit;++oi){
                        cout<<'0';
                    }
                    cout<<'1';
                    vcur-=v[Iit];
                }
            }
            cout<<'\n';
            continue;
        }
    }
    return 0;
}