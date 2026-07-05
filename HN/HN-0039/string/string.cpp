#include <bits/stdc++.h>
using namespace std;
#define int long long
int T,n,c,sum;
string s;
bool t[100010];
bool ck(int l,int r){
    for(int x=l;x<=r;x++)if(t[x]!=(s[x-l]-'0'))return 0;
    return 1;
}
bool gt(int l,int r){
    for(int x=l;x<=r;x++){
        if(t[x]>(s[x-l]-'0'))return 0;
        else if(t[x]<(s[x-l]-'0'))return 1;
    }
    if(r-l+1<n)return 1;
    return 0;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    for(int _=1;_<=T;_++){
        cin>>n>>sum>>s;
        if(c<=3){
            int zd=0;
            for(int x=n;x<=15;x++){
                for(int y=0;y<(1<<x);y++){
                    for(int z=0;z<x;z++){
                        t[z]=((y>>z)&1);
                    }
                    int ok=0;
                    for(int z=0;z+n-1<x;z++){
                        if(ck(z,z+n-1)==1)ok=1;
                    }
                    if(ok==0)continue;
                    int tot=0;
                    for(int z=0;z<x;z++){
                        for(int k=z;k<x;k++){
                            tot+=gt(z,k);
                        }
                    }
                    if(tot==sum){
                        zd=1;
                        for(int y=0;y<x;y++){
                            cout<<t[y];
                        }
                        cout<<'\n';
                        break;
                    }
                }
                if(zd==1)break;
            }
            if(zd==0){
                cout<<"Impossible\n";
            }
        }
    }
}