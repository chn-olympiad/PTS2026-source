//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
const int N=2005,inf=19198100;
int n,k,su,po[17],rec[19],ls,res,a[N],ans,flg,pd,f[N],fl[N],fd[N];
string s;
int solv(int l,int r){
    for(int i=1;i<=n;++i){
        if(l+i-1>r) break;
        if(a[i]<rec[l+i-1]){
            return 2;
        }
        if(a[i]>rec[l+i-1]) return 0;
    }
    if(r-l+1==n) return 1;
    if(n>r-l+1) return 0;
    else return 2;
}
int get_ans(int x){
    if(x>=n){
        return (x+x-n+2)*(n-1)/2;
    }
    return x*(x+1)/2;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    po[0]=1;
    for(int i=1;i<=15;++i){
        po[i]=po[i-1]*2;
    }
    while(T--){
        flg=0;
        cin>>n>>k;
        cin>>s;
        for(int i=0;i<n;++i){
            a[i+1]=s[i]-'0';
        }
        if(n<=15&&k<=200){
            for(int cnt=n;cnt<=15;++cnt){
                for(su=0;su<po[cnt];++su){
                    ans=0;
                    pd=0;
                    ls=su;
                    for(int u=1;u<=cnt;++u){
                        rec[u]=ls%2;
                        ls/=2;
                    }
                    for(int l=1;l<=cnt;++l){
                        for(int r=l;r<=cnt;++r){
                            res=114514;
                            res=solv(l,r);
                            if(res==0){
                                ++ans;
                            }else if(res==1){
                                pd=1;
                            }
                        }
                    }
                    if(pd==1&&ans==k){
                        flg=1;
                        for(int i=1;i<=cnt;++i){
                            cout<<rec[i];
                        }
                        cout<<endl;
                        break;
                    }
                }
                if(flg==1) break;
            }

        }else{
            for(int i=0;i<=k;++i){
                f[i]=inf;
                fl[i]=0;
                fd[i]=0;
            }
            if((n+2)*(n-1)/2>k){
                cout<<"Impossible\n";
                continue;
            }
            fl[0]=0;

            for(int i=1;i<k;++i){
                f[i]=inf;

                for(int j=1;get_ans(j)<=i;++j){
                    //cout<<j<<endl;
                    if(i==get_ans(j)&&j<f[i]){
                        f[i]=j;
                        fd[i]=j;
                        fl[i]=0;
                    }
                    if(f[i-get_ans(j)]+1+j<f[i]){
                        f[i]=f[i-get_ans(j)]+1+j;
                        fd[i]=j;
                        fl[i]=i-get_ans(j);
                    }
                }

            }
            for(int j=n;get_ans(j)<=k;++j){
                //cout<<j<<endl;
                if(k==get_ans(j)&&j<f[k]){
                    f[k]=j;
                    fd[k]=j;
                    fl[k]=0;
                }
                if(f[k-get_ans(j)]+1+j<f[k]){
                    f[k]=f[k-get_ans(j)]+1+j;
                    fd[k]=j;
                    fl[k]=k-get_ans(j);
                }
            }

            while(1){
                for(int i=1;i<=fd[k];++i){
                    cout<<"0";
                }
                if(fl[k]!=0){
                    cout<<"1";
                    k=fl[k];
                }else{
                    break;
                }

            }

            cout<<"\n";
            flg=1;
            /*
            while(k){
                for(int i=1;;++i){
                    int u=get_ans(i);
                    if(u==k){
                        flg=1;
                        for(int j=1;j<=i;++j){
                            cout<<"0";
                        }
                        cout<<"\n";
                        k=0;
                        break;
                    }else if(u>k){
                        flg=1;
                        for(int j=1;j<i;++j){
                            cout<<"0";
                        }
                        cout<<"1";
                        k-=get_ans(i-1);
                        break;
                    }
                }
            }
            */
        }
        if(flg==0){
            cout<<"Impossible\n";
        }
    }
    return 0;
}
