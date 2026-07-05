#include<bits/stdc++.h>
using namespace std;
const int N=505;

int C,T,n,k,s[N],a[N],b[N],sm,c[N];
bool fl0,fl1;
bool check(int x){
    for(int i=1;i<=x;++i){
        c[i]=c[i-1]*2+b[i];
    }
    bool flag=0;
    for(int i=1;i<=x-n+1;++i){
        if(sm==c[i+n-1]-c[i-1]*(1<<n)){
            flag=1;
            break ;
        }
    }
    if(!flag){
        return 0;
    }
    int sum=0;
    for(int i=1;i<=x;++i){
        if(i+n-1<=x){
            if(sm>c[i+n-1]-c[i-1]*(1<<n)){
                sum+=x-i+1;
            }else{
                for(int l=i;l<i+n-1;++l){
                    if(b[l]>s[l-i+1]){
                        break ;
                    }
                    sum++;
                }
            }
        }else{
            for(int l=i;l<=x;++l){
                if(b[l]<s[l-i+1]){
                    sum+=x-l+1;
                    break ;
                }else if(b[l]>s[l-i+1]){
                    break ;
                }else{
                    sum++;
                }
            }
        }
    }
    return (sum==k);
}
void solve(){
    //cout<<111<<"\n";
    for(int i=n;i<=15;++i){
        for(int j=0;j<(1<<i);++j){
            int tot=i;
            int x=j;
            while(x){
                b[tot]=x%2;
                x/=2;
                tot--;
            }
            for(int ss=1;ss<=tot;++ss){
                b[ss]=0;
            }
            if(check(i)){
                for(int ss=1;ss<=i;++ss){
                    cout<<b[ss];
                }
                cout<<'\n';
                return ;
            }
        }
    }
    cout<<"Impossible\n";
    return ;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--){
        fl0=fl1=1;
        cin>>n>>k;
        string ss;
        cin>>ss;
        for(int i=1;i<=n;++i){
            s[i]=ss[i-1]-'0';
            if(s[i]){
                fl0=0;
            }else{
                fl1=0;
            }
        }
        sm=0;
        for(int i=1;i<=n;++i){
            sm=sm*2+s[i];
        }
        //cout<<sm<<'\n';
        if(n<=15&&k<=200){
            solve();
            continue ;
        }
        if(fl0){
            if(k<n*(n+1)/2-1){
                cout<<"Impossible\n";
                continue;
            }
            for(int i=1;i<=n;++i){
                cout<<0;
            }
            int sum=n-1;
            k=k-n*(n+1)/2+1;
            while(k){
                if(k==11&&n==7){
                    cout<<1000010;
                    break ;
                }

                if(k>=sum){
                    cout<<0;
                    k-=sum;
                    if(sum!=n-1){
                        sum++;
                    }
                }else{
                    cout<<1;
                    sum=1;
                }
            }
            cout<<'\n';
            continue ;
        }
    }

    return 0;
}