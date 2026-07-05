#include<bits/stdc++.h>
using namespace std;
int n,m;
const int NM=255;
typedef int abt;
abt a[NM],b[NM];
int ah,at;
int adv(const int&x,const int&d){
    return (x+d+NM)%NM;
}
bitset<NM>opt;
bool dfs(int len){
    if(len==m){
        for(int i=ah,j=1;j<=m;i=adv(i,1),++j){
            if(a[i]!=b[j]){
                return 0;
            }
        }
        cout<<"Yes\n";
        for(int l=n;l>len;--l){
            cout<<int(opt[l])+1<<' ';
        }
        cout<<"\n";
        return 1;
    }
    abt x1,x2;

    x1=a[ah],x2=a[adv(ah,1)];
    ah=adv(ah,2);
    at=adv(at,1);
    a[at]=x1^x2;
    opt[len]=0;
    if(dfs(len-1)) return 1;
    at=adv(at,-1);
    ah=adv(ah,-2);
    a[ah]=x1,a[adv(ah,1)]=x2;

    x1=a[at],x2=a[adv(at,-1)];
    at=adv(at,-2);
    ah=adv(ah,-1);
    a[ah]=x1^x2;
    opt[len]=1;
    if(dfs(len-1)) return 1;
    ah=adv(ah,1);
    at=adv(at,2);
    a[at]=x1,a[adv(at,-1)]=x2;
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int Tc,Ts;
    abt xorsum;
    for(cin>>Tc>>Ts;Ts;--Ts){
        cin>>n>>m;
        for(int i=1;i<=n;++i){
            cin>>a[i];
        }
        for(int i=1;i<=m;++i){
            cin>>b[i];
        }
        if(Tc<=2){
            ah=1,at=n;
            if(!dfs(n))cout<<"No\n";
            continue;
        }
        else if(Tc==3){
            xorsum=0;
            for(int i=1;i<=n;++i){
                xorsum^=a[i];
            }
            if(xorsum==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i){
                    cout<<"1 ";
                }
                cout<<"\n";
            }
            else{
                cout<<"No\n";
            }
            continue;
        }
    }
    return 0;
}