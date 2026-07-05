#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int n,k;
string t;
bool s[N];
namespace S1{
    void solve(){
        int mp=0;
        for(int c=n;c<=15;c++){
            for(int p=0;p<(1<<c);p++){
                bool w[16];
                int x=p;
                for(int i=c;i>=1;i--){
                    w[i]=x&1;
                    x>>=1;
                }
                int tmp=1;
                for(int d=0;d<=c-n;d++){
                    int tp=0;
                    for(int i=1;i<=n;i++){
                        if(w[i+d]!=s[i]){
                            tp=1;
                            break;
                        }
                    }
                    if(!tp){
                        tmp=0;
                        break;
                    }
                }
                if(tmp) continue;
                int tot=0;
                for(int l=1;l<=c;l++){
                    int tmp=0;
                    for(int r=l;r<=c;r++){
                        if(r-l+1<=n){
                            if(w[r]<s[r-l+1]) tmp=1;
                            if(tmp==0&&w[r]>s[r-l+1]) break;
                        }
                        if(r-l+1==n&&tmp==0) break;
                        tot++;
                    }
                }
                if(tot==k){
                    mp=1;
                    for(int i=1;i<=c;i++) cout<<w[i];
                    cout<<endl;
                    break;
                }
            }
            if(mp) break;
        }
        if(!mp) cout<<"Impossible"<<endl;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n>>k>>t;
        for(int i=0;i<t.size();i++)
            s[i+1]=(t[i]=='1');
        S1::solve();
    }
    return 0;
}
