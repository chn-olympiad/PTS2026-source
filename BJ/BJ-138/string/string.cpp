#include<bits/stdc++.h>
using namespace std;
const int inf=1e9;
int c,t,n,k,f[15][32768],g[2005];
string s;
string trans(int x,int len){
    string y="";
    for(int i=len;i>=0;i--){
        if((x>>i)&1) y.push_back('1');
        else y.push_back('0');
    }
    return y;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        if(c<=3){
            f[0][0]=(trans(0,0)<s),f[0][1]=(trans(1,0)<s);
            for(int i=1;i<15;i++){
                for(int j=0;j<(1<<(i+1));j++){
                    int x=0;
                    f[i][j]=f[i-1][j>>1];
                    for(int d=0;d<=i;d++){
                        if((j>>d)&1) x|=(1<<d);
                        if(trans(x,d)<s) f[i][j]++;
                    }
                }
            }
            bool ans=0;
            for(int i=n-1;i<15;i++){
                for(int j=0;j<(1<<(i+1));j++){
                    if(f[i][j]!=k) continue;
                    int x=j;
                    for(int y=0;y<=i-(n-1);y++){
                        if(trans(x&((1<<n)-1),n-1)==s){
                            ans=1;
                            break;
                        }
                        x>>=1;
                    }
                    if(ans){
                        cout<<trans(j,i)<<"\n";
                        break;
                    }
                }
                if(ans) break;
            }
            if(!ans) cout<<"Impossible\n";
            for(int i=0;i<15;i++)
                for(int j=0;j<(1<<(i+1));j++) f[i][j]=0;
        }
        else{
            for(int i=0;i<=k;i++) g[i]=inf;
            int x=n*(n+1)/2-1;
            for(int i=n;x<=k;i++)
                g[x]=i,x+=n-1;
            for(int i=n*(n+1)/2;i<=k;i++){
                x=0;
                for(int j=1;x<=i;j++){
                    x+=min(j,n-1);
                    if(x>i) break;
                    g[i]=min(g[i],g[i-x]+j+1);
                }
            }
            if(g[k]==inf) cout<<"Impossible\n";
            else{
                x=k;
                while(x){
                    int d=0;
                    for(int i=1;d<=x;i++){
                        d+=min(i,n-1);
                        if(d==x){
                            for(int j=1;j<=i;j++) cout<<0;
                            cout<<"\n";
                            x=0;
                            break;
                        }
                        if(g[x]==g[x-d]+1+i){
                            for(int j=1;j<=i;j++) cout<<0;
                            cout<<1;
                            x-=d;
                            break;
                        }
                    }
                }
            }
        }
    }
    return 0;
}