#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define debug(a) cout<<#a<<"="<<a<<"\n";
using namespace std;
const long long N=2e5+7;
long long n,m,a[N],ff[N],ans=0;
string c;
void dfs(long long x,long long len){
    if(x>len){
        bool f=0;
        rep(i,1,len-n+1){
            bool f2=1;
            rep(j,1,n){
                if(ff[i+j-1]!=a[j]){
                    f2=0;
                    break;
                }
            }
            if(f2){
                f=1;
                break;
            }
        }
        if(f==0) return;
        long long s=0;
        rep(l,1,len){
            rep(r,l,len){
                string c2="";
                rep(i,l,r){
                    c2+=(char)(ff[i]+'0');
                }
                if(c2<c) s++;
            }
        }
        if(s==m){
            rep(i,1,len) cout<<ff[i];
            cout<<"\n";
            ans=1;
        }
        return;
    }
    ff[x]=0;
    dfs(x+1,len);
    if(ans) return;
    ff[x]=1;
    dfs(x+1,len);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int id,T;
    cin>>id>>T;
    while(T--){
        cin>>n>>m;
        c="";
        rep(i,1,n){
            char x;
            cin>>x;
            c+=x;
            a[i]=x-'0';
        }
        if(id>=4&&id<=6){
            if(n==1||(1+n)*n/2-1>m){
                cout<<"Impossible\n";
                continue;
            }
            m-=(1+n)*n/2-1;
            rep(i,1,n) cout<<0;
            long long s=n;
            while(m){
                if(min(n-1,s+1)<=m){
                    cout<<0;
                    m-=min(n-1,s+1);
                    s++;
                }
                else{
                    cout<<1;
                    s=0;
                }
            }
            cout<<"\n";
            continue;
        }
        ans=0;
        rep(i,n,15){
            dfs(1,i);
            if(ans) break;
        }
        if(!ans) cout<<"Impossible\n";
    }
    return 0;
}